#include <iostream>
#include <stdexcept>
#include "config/config.h"
#include "processes/processes.h"
#include "ipc/sharedMemory.h"
#include <new>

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

    // Oproznienie bufora przed utworzeniem procesow
    std::cout.flush();

    int result = runSuppliers(shmId);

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