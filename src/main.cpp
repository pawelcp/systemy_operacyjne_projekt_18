#include <iostream>
#include <stdexcept>
#include <new>
#include "config/config.h"
#include "processes/processes.h"
#include "ipc/sharedMemory.h"
#include "ipc/semaphores.h"

int main()
{
    std::cout << "Montownia - symulacja hali produkcyjnej\n";
    Config config{};
    try
    {
        readConfig(config);
        printConfig(config);
    }
    catch (const std::runtime_error& error)
    {
        std::cerr << "Blad: " << error.what() << '\n';
        return 1;
    }

    int shmId = createSharedMemory();
    if (shmId == -1)
        return 1;

    Warehouse* warehouse = attachSharedMemory(shmId);
    if (!warehouse)
    {
        removeSharedMemory(shmId);
        return 1;
    }

    new (warehouse) Warehouse{};
    warehouse->capacity = config.warehouseCapacity;

    int semId = createSemaphore();
    if (semId == -1)
    {
        detachSharedMemory(warehouse);
        removeSharedMemory(shmId);
        return 1;
    }

    int conveyorShmId = createConveyorMemory(config.conveyorCapacity);
    if (conveyorShmId == -1)
    {
        removeSemaphore(semId);
        detachSharedMemory(warehouse);
        removeSharedMemory(shmId);
        return 1;
    }

    Conveyor* conveyor = attachConveyorMemory(conveyorShmId);
    if (!conveyor)
    {
        removeSharedMemory(conveyorShmId);
        removeSemaphore(semId);
        detachSharedMemory(warehouse);
        removeSharedMemory(shmId);
        return 1;
    }

    // Tylko rodzic inicjalizuje tasme i tablice produktow.
    new (conveyor) Conveyor{};
    conveyor->capacity = config.conveyorCapacity;
    conveyor->maxWeight = config.conveyorMaxWeight;
    ProductType* products = getConveyorProducts(conveyor);
    new (products) ProductType[conveyor->capacity]{};

    std::cout << "Utworzono magazyn | ID: " << shmId
              << " | Pojemnosc: " << warehouse->capacity << '\n'
              << "Utworzono semafory | ID: " << semId << '\n'
              << "Utworzono tasme | ID: " << conveyorShmId
              << " | Pojemnosc: " << conveyor->capacity
              << " | Udzwig: " << conveyor->maxWeight << std::endl;

    // Rodzic powiadamia odbiorce o zakonczeniu produkcji.
    int result = runProcesses(shmId, semId, *warehouse,
                              conveyorShmId, *conveyor, config.truckCapacity);

    std::cout << "\n----- STAN MAGAZYNU -----\n";
    for (int i = 0; i < 4; i++)
        std::cout << "P" << i + 1 << ": " << warehouse->components[i] << '\n';

    std::cout << "Zajetosc: " << warehouse->occupiedCapacity
              << "/" << warehouse->capacity << '\n';
    std::cout << "\n----- STAN TASMY -----\n"
              << "Liczba produktow: " << conveyor->count << "/" << conveyor->capacity << '\n'
              << "Aktualna masa: " << conveyor->currentWeight << "/" << conveyor->maxWeight
              << "\n----------------------\n";

    // Nawet po bledzie probujemy zwolnic wszystkie zasoby.
    if (!detachSharedMemory(conveyor))
        result = 1;
    if (!removeSharedMemory(conveyorShmId))
        result = 1;
    if (!removeSemaphore(semId))
        result = 1;
    if (!detachSharedMemory(warehouse))
        result = 1;
    if (!removeSharedMemory(shmId))
        result = 1;

    return result;
}