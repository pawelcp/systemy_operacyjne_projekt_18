#include "processes.h"
#include "ipc/semaphores.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <cerrno>
#include <string>
#include <csignal>

// Uruchomienie procesu potomnego
static pid_t startProcess(const char* path, const char* name,
                          int type, int shmId, int semId,
                          int conveyorShmId = -1, int truckCapacity = 0)
{
    pid_t childPid = fork();

    if (childPid == -1)
    {
        perror("fork");
        return -1;
    }

    // Proces potomny
    if (childPid == 0)
    {
        std::string processType = std::to_string(type);
        std::string sharedMemoryId = std::to_string(shmId);
        std::string semaphoreId = std::to_string(semId);

        // Odbiorca dostaje ID tasmy, ID semaforow i ladownosc L.
        if (type == 0)
        {
            std::string capacity = std::to_string(truckCapacity);
            execl(path, name, sharedMemoryId.c_str(), semaphoreId.c_str(),
                  capacity.c_str(), nullptr);
        }
        else if (conveyorShmId == -1)
        {
            execl(path, name, processType.c_str(), sharedMemoryId.c_str(),
                  semaphoreId.c_str(), nullptr);
        }
        else
        {
            std::string conveyorId = std::to_string(conveyorShmId);
            execl(path, name, processType.c_str(), sharedMemoryId.c_str(),
                  semaphoreId.c_str(), conveyorId.c_str(), nullptr);
        }

        perror(path);
        _exit(1);
    }

    // Zwrocenie PID procesu potomnego
    return childPid;
}

// Zakonczenie dostaw i obudzenie oczekujacych stanowisk
static bool finishDeliveries(Warehouse& warehouse, int semId)
{
    if (!lockSemaphore(semId))
    {
        return false;
    }

    warehouse.deliveriesFinished = true;

    bool success = true;

    // Obudzenie stanowiska S1
    if (warehouse.waitingS1)
    {
        if (notifyStation(semId, STATION_S1))
        {
            warehouse.waitingS1 = false;
        }
        else
        {
            success = false;
        }
    }

    // Obudzenie stanowiska S2
    if (warehouse.waitingS2)
    {
        if (notifyStation(semId, STATION_S2))
        {
            warehouse.waitingS2 = false;
        }
        else
        {
            success = false;
        }
    }

    if (!unlockSemaphore(semId))
    {
        return false;
    }

    return success;
}

// Po zakonczeniu obu stanowisk odbiorca musi jeszcze oproznic tasme.
static bool finishProduction(Conveyor& conveyor, int semId)
{
    if (!lockConveyor(semId))
        return false;

    conveyor.productionFinished = true;
    bool ok = notifyIfWaiting(semId, PRODUCT_READY, conveyor.receiverWaiting);
    if (!unlockConveyor(semId))
        return false;

    return ok;
}

// Zatrzymanie pozostalych dzieci po bledzie, np. braku programu receiver.
static void stopChildren(pid_t children[], int count)
{
    for (int i = 0; i < count; i++)
    {
        if (children[i] > 0 && kill(children[i], SIGTERM) == -1 && errno != ESRCH)
            perror("kill");
    }

    for (int i = 0; i < count; i++)
    {
        if (children[i] <= 0)
            continue;
        while (waitpid(children[i], nullptr, 0) == -1)
        {
            if (errno == EINTR)
                continue;
            perror("waitpid");
            break;
        }
    }
}

int runProcesses(int shmId, int semId, Warehouse& warehouse,
                 int conveyorShmId, Conveyor& conveyor, int truckCapacity)
{
    const int supplierCount = 4;
    const int stationCount = 2;
    const int total = supplierCount + stationCount + 1;
    pid_t children[total]{};

    // Kolejnosc w tablicy: P1-P4, S1-S2, odbiorca.
    for (int i = 0; i < total; i++)
    {
        if (i < supplierCount)
            children[i] = startProcess("./build/supplier", "supplier",
                                       i + 1, shmId, semId);
        else if (i < supplierCount + stationCount)
            children[i] = startProcess("./build/station", "station",
                                       i - supplierCount + 1, shmId, semId, conveyorShmId);
        else
            children[i] = startProcess("./build/receiver", "receiver",
                                       0, conveyorShmId, semId, -1, truckCapacity);

        if (children[i] == -1)
        {
            stopChildren(children, total);
            return 1;
        }
    }

    int suppliersLeft = supplierCount;
    int stationsLeft = stationCount;

    // Czekamy na dowolne dziecko, aby szybko wykryc awarie odbiorcy.
    for (int left = total; left > 0; left--)
    {
        int status;
        pid_t pid;
        do
        {
            pid = waitpid(-1, &status, 0);
        }
        while (pid == -1 && errno == EINTR);

        if (pid == -1)
        {
            perror("waitpid");
            stopChildren(children, total);
            return 1;
        }

        int index = 0;
        while (index < total && children[index] != pid)
            index++;

        if (index == total)
        {
            stopChildren(children, total);
            return 1;
        }

        children[index] = 0;
        std::cout << "Rodzic odebral status procesu PID: " << pid << std::endl;

        bool ok = WIFEXITED(status) && WEXITSTATUS(status) == 0;
        if (ok && index < supplierCount)
        {
            suppliersLeft--;
            if (suppliersLeft == 0)
                ok = finishDeliveries(warehouse, semId);
        }
        else if (ok && index < supplierCount + stationCount)
        {
            stationsLeft--;
            if (stationsLeft == 0)
                ok = finishProduction(conveyor, semId);
        }

        if (!ok)
        {
            std::cerr << "Blad procesu lub komunikacji IPC, PID: " << pid << '\n';
            stopChildren(children, total);
            return 1;
        }
    }
    return 0;
}