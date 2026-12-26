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
                          int type, int shmId, int semId)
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

        execl(path, name,
              processType.c_str(),
              sharedMemoryId.c_str(),
              semaphoreId.c_str(),
              nullptr);

        perror("execl");
        _exit(1);
    }

    // Zwrocenie PID procesu potomnego
    return childPid;
}

// Oczekiwanie na zakonczenie konkretnego procesu
static bool waitForProcess(pid_t pid)
{
    int status;

    while (waitpid(pid, &status, 0) == -1)
    {
        if (errno == EINTR)
        {
            continue;
        }

        perror("waitpid");
        return false;
    }

    std::cout << "Rodzic odebral status procesu PID: "
              << pid << std::endl;

    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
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

int runProcesses(int shmId, int semId, Warehouse& warehouse)
{
    pid_t suppliers[4]{};
    pid_t stations[2]{};

    int supplierCount = 0;
    int stationCount = 0;
    int result = 0;

    // Uruchomienie dostawcow
    for (int i = 0; i < 4; i++)
    {
        pid_t pid = startProcess("./build/supplier", "supplier",
                                 i + 1, shmId, semId);

        if (pid == -1)
        {
            result = 1;
            break;
        }

        suppliers[i] = pid;
        supplierCount++;
    }

    // Uruchomienie stanowisk produkcyjnych
    if (result == 0)
    {
        for (int i = 0; i < 2; i++)
        {
            pid_t pid = startProcess("./build/station", "station",
                                     i + 1, shmId, semId);

            if (pid == -1)
            {
                result = 1;
                break;
            }

            stations[i] = pid;
            stationCount++;
        }
    }

    // Oczekiwanie na zakonczenie dostawcow
    for (int i = 0; i < supplierCount; i++)
    {
        if (!waitForProcess(suppliers[i]))
        {
            result = 1;
        }
    }

    // Powiadomienie stanowisk o zakonczeniu dostaw
    if (!finishDeliveries(warehouse, semId))
    {
        result = 1;

        // Awaryjne zakonczenie stanowisk po bledzie IPC
        for (int i = 0; i < stationCount; i++)
        {
            if (kill(stations[i], SIGTERM) == -1 && errno != ESRCH)
            {
                perror("kill");
            }
        }
    }

    // Oczekiwanie na zakonczenie stanowisk
    for (int i = 0; i < stationCount; i++)
    {
        if (!waitForProcess(stations[i]))
        {
            result = 1;
        }
    }

    return result;
}