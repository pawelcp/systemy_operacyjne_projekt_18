#include "conveyor/conveyor.h"
#include <iostream>
#include <unistd.h>
#include <string>
#include <sstream>
#include "warehouse/warehouse.h"
#include "ipc/sharedMemory.h"
#include "ipc/semaphores.h"

// Konwersja i walidacja identyfikatora IPC
static bool parseIpcId(const std::string& input, int& id)
{
    std::istringstream stream(input);
    char extra;

    if (!(stream >> id) || (stream >> extra) || id < 0)
    {
        return false;
    }

    return true;
}


// Stanowisko zachowuje jeden produkt do czasu odlozenia go na tasme.
static bool putOnConveyor(Conveyor& conveyor, int semId, ProductType type)
{
    ProductType* products = getConveyorProducts(&conveyor);
    SemaphoreIndex event = (type == ProductType::S1) ? SPACE_S1 : SPACE_S2;

    while (true)
    {
        if (!lockConveyor(semId))
            return false;

        // Po wybudzeniu sprawdzamy ponownie oba limity.
        if (addProduct(conveyor, products, type))
        {
            std::cout << "Odlozono S" << static_cast<int>(type)
                      << " | Na tasmie: " << conveyor.count << "/" << conveyor.capacity
                      << " | Masa: " << conveyor.currentWeight << "/" << conveyor.maxWeight
                      << std::endl;

            bool ok = notifyIfWaiting(semId, PRODUCT_READY, conveyor.receiverWaiting);
            if (!unlockConveyor(semId))
                return false;
            return ok;
        }

        // Zgloszenie oczekiwania musi nastapic przed zwolnieniem blokady.
        if (type == ProductType::S1)
            conveyor.waitingS1 = true;
        else
            conveyor.waitingS2 = true;

        std::cout << "S" << static_cast<int>(type)
                  << " czeka na miejsce na tasmie" << std::endl;

        if (!unlockConveyor(semId))
            return false;
        if (!waitForEvent(semId, event))
            return false;
    }
}

static bool runStation(StationType station, Warehouse& warehouse,
                       Conveyor& conveyor, int semId)
{
    bool isS1 = station == StationType::S1;
    ProductType product = isS1 ? ProductType::S1 : ProductType::S2;
    SemaphoreIndex event = isS1 ? STATION_S1 : STATION_S2;
    int produced = 0;

    while (true)
    {
        if (!lockSemaphore(semId))
            return false;

        if (takeComponents(warehouse, station))
        {
            std::cout << "Stanowisko S" << static_cast<int>(station)
                      << " pobralo podzespoly | Zajetosc: "
                      << warehouse.occupiedCapacity << "/" << warehouse.capacity
                      << std::endl;

            // Zwalniamy magazyn przed proba zajecia tasmy.
            if (!unlockSemaphore(semId))
                return false;

            if (!putOnConveyor(conveyor, semId, product))
                return false;

            produced++;
            continue;
        }

        if (warehouse.deliveriesFinished)
        {
            if (!unlockSemaphore(semId))
                return false;
            break;
        }

        if (isS1)
            warehouse.waitingS1 = true;
        else
            warehouse.waitingS2 = true;

        std::cout << "Stanowisko S" << static_cast<int>(station)
                  << " oczekuje na podzespoly" << std::endl;

        if (!unlockSemaphore(semId))
            return false;
        if (!waitForStation(semId, event))
            return false;
    }

    std::cout << "Stanowisko S" << static_cast<int>(station)
              << " | Wyprodukowano: " << produced << std::endl;
    return true;
}

int main(int argc, char* argv[])
{
    if (argc != 5)
    {
        std::cerr << "Uzycie: ./build/station <typ> <ID magazynu> "
                  << "<ID semaforow> <ID tasmy>\n";
        return 1;
    }

    std::string input = argv[1];
    if (input.length() != 1 || input[0] < '1' || input[0] > '2')
    {
        std::cerr << "Blad: Niepoprawny typ stanowiska (1-2)\n";
        return 1;
    }

    StationType station = static_cast<StationType>(input[0] - '0');
    int shmId, semId, conveyorShmId;
    if (!parseIpcId(argv[2], shmId) || !parseIpcId(argv[3], semId)
        || !parseIpcId(argv[4], conveyorShmId))
    {
        std::cerr << "Blad: Niepoprawny identyfikator IPC\n";
        return 1;
    }

    Warehouse* warehouse = attachSharedMemory(shmId);
    if (!warehouse)
        return 1;

    Conveyor* conveyor = attachConveyorMemory(conveyorShmId);
    if (!conveyor)
    {
        detachSharedMemory(warehouse);
        return 1;
    }

    std::cout << "Stanowisko S" << input << " | PID: " << getpid()
              << " | PPID: " << getppid() << " | SHM ID: " << shmId
              << " | SEM ID: " << semId << " | Tasma ID: " << conveyorShmId
              << std::endl;

    bool ok = runStation(station, *warehouse, *conveyor, semId);
    if (!detachSharedMemory(conveyor))
        ok = false;
    if (!detachSharedMemory(warehouse))
        ok = false;

    return ok ? 0 : 1;
}