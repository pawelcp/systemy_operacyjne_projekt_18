#include <iostream>
#include <stdexcept>
#include "config/config.h"
#include "processes/processes.h"
#include "ipc/sharedMemory.h"
#include "ipc/semaphores.h"
#include <new>
#include "conveyor/conveyor.h"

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
        // Obsluga bledu odczytu danych
        std::cerr << "Blad: " << error.what() << '\n';
        return 1;
    }

    // Utworzenie segmentu pamieci dzielonej
    int shmId = createSharedMemory();

    if (shmId == -1)
    {
        return 1;
    }

    // Podlaczenie magazynu do procesu glownego
    Warehouse* warehouse = attachSharedMemory(shmId);

    if (warehouse == nullptr)
    {
        removeSharedMemory(shmId);
        return 1;
    }

    // Inicjalizacja magazynu w pamieci dzielonej
    new (warehouse) Warehouse{};

    warehouse->capacity = config.warehouseCapacity;

    std::cout << "Utworzono magazyn | ID: " << shmId
            << " | Pojemnosc: " << warehouse->capacity
            << std::endl;

    // Utworzenie semafora do synchronizacji dostepu do magazynu
    int semId = createSemaphore();

    if (semId == -1)
    {
        // Sprzatanie wczesniej utworzonych zasobow
        detachSharedMemory(warehouse);
        removeSharedMemory(shmId);
        return 1;
    }

    std::cout << "Utworzono semafor | ID: " << semId << std::endl;

    // Utworzenie pamieci dzielonej tasmy
    int conveyorShmId = createConveyorMemory(config.conveyorCapacity);

    if (conveyorShmId == -1)
    {
        removeSemaphore(semId);
        detachSharedMemory(warehouse);
        removeSharedMemory(shmId);
        return 1;
    }

    // Podlaczenie tasmy do procesu glownego
    Conveyor* conveyor = attachConveyorMemory(conveyorShmId);

    if (conveyor == nullptr)
    {
        removeSharedMemory(conveyorShmId);
        removeSemaphore(semId);
        detachSharedMemory(warehouse);
        removeSharedMemory(shmId);
        return 1;
    }

    // Inicjalizacja struktury tasmy
    new (conveyor) Conveyor{};

    conveyor->capacity = config.conveyorCapacity;
    conveyor->maxWeight = config.conveyorMaxWeight;

    // Uzyskanie adresu tablicy produktow
    ProductType* products = getConveyorProducts(conveyor);

    // Inicjalizacja tablicy produktow w pamieci dzielonej
    new (products) ProductType[conveyor->capacity]{};

    std::cout << "Utworzono tasme | ID: " << conveyorShmId
              << " | Pojemnosc: " << conveyor->capacity
              << " | Udzwig: " << conveyor->maxWeight
              << std::endl;

    // Oproznienie bufora przed utworzeniem procesow
    std::cout.flush();

    int result = runProcesses(shmId, semId, *warehouse);

    // Stan magazynu po zakonczeniu dostawcow
    std::cout << "\n----- STAN MAGAZYNU -----\n";

    for (int i = 0; i < 4; i++)
    {
        std::cout << "P" << i + 1 << ": "
                << warehouse->components[i] << '\n';
    }

    std::cout << "Zajetosc: " << warehouse->occupiedCapacity
            << "/" << warehouse->capacity << '\n';

    std::cout << "-------------------------\n";

    // Stan tasmy po zakonczeniu procesow
    std::cout << "\n----- STAN TASMY -----\n";

    std::cout << "Liczba produktow: "
              << conveyor->count << "/"
              << conveyor->capacity << '\n';

    std::cout << "Aktualna masa: "
              << conveyor->currentWeight << "/"
              << conveyor->maxWeight << '\n';

    std::cout << "----------------------\n";

    if (!removeSemaphore(semId))
    {
        result = 1;
    }

    // Odlaczenie pamieci dzielonej tasmy
    if (!detachSharedMemory(conveyor))
    {
        result = 1;
    }

    // Usuniecie segmentu pamieci tasmy
    if (!removeSharedMemory(conveyorShmId))
    {
        result = 1;
    }

    if (!detachSharedMemory(warehouse))
    {
        result = 1;
    }

    if (!removeSharedMemory(shmId))
    {
        result = 1;
    }

    return result;
}