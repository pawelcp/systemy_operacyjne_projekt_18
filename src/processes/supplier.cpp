#include <iostream>
#include <unistd.h>
#include <string>
#include <sstream>
#include "warehouse/component.h"
#include "ipc/sharedMemory.h"
#include "ipc/semaphores.h"
#include "warehouse/warehouse.h"
#include <random>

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

int main(int argc, char* argv[])
{
    // Sprawdzenie liczby argumentow
    if (argc != 4)
    {
        std::cerr << "Uzycie: ./build/supplier <typ podzespolu> "
                  << "<ID pamieci dzielonej> <ID semafora>\n";
        return 1;
    }

    std::string input = argv[1];
    std::string sharedMemoryId = argv[2];
    std::string semaphoreId = argv[3];

    // Sprawdzenie poprawnosci typu podzespolu
    if (input.length() != 1 || input[0] < '1' || input[0] > '4')
    {
        std::cerr << "Blad: Niepoprawny typ podzespolu (1-4)\n";
        return 1;
    }

    // Konwersja znaku na typ podzespolu
    ComponentType componentType = static_cast<ComponentType>(input[0] - '0');

    // Walidacja ID pamieci dzielonej
    int shmId;

    if (!parseIpcId(sharedMemoryId, shmId))
    {
        std::cerr << "Blad: Niepoprawne ID pamieci dzielonej\n";
        return 1;
    }

    // Walidacja ID semafora
    int semId;

    if (!parseIpcId(semaphoreId, semId))
    {
        std::cerr << "Blad: Niepoprawne ID semafora\n";
        return 1;
    }

    // Podlaczenie pamieci dzielonej magazynu
    Warehouse* warehouse = attachSharedMemory(shmId);

    if (warehouse == nullptr)
    {
        return 1;
    }

    // Informacje o procesie dostawcy
    std::cout << "Dostawca P" << static_cast<int>(componentType)
              << " | PID: " << getpid()
              << " | PPID: " << getppid()
              << " | SHM ID: " << shmId
              << " | SEM ID: " << semId
              << std::endl;


    // Zajecie semafora magazynu
    // Generator losowych odstepow miedzy dostawami
    std::mt19937 generator(getpid());
    std::uniform_int_distribution<int> deliveryTime(1, 3);

    // Tymczasowa liczba prob dostawy
    const int deliveryAttempts = 5;

    for (int i = 0; i < deliveryAttempts; i++)
    {
        // Symulacja czasu dostawy
        sleep(deliveryTime(generator));

        // Zajecie semafora magazynu
        if (!lockSemaphore(semId))
        {
            detachSharedMemory(warehouse);
            return 1;
        }

        // Poczatek sekcji krytycznej
        // Proba dostarczenia podzespolu
        if (addComponent(*warehouse, componentType))
        {
            std::cout << "Dostawca P" << static_cast<int>(componentType)
                    << " dostarczyl podzespol | Zajetosc: "
                    << warehouse->occupiedCapacity << "/"
                    << warehouse->capacity << std::endl;

            // Powiadomienie stanowiska S1
            if (warehouse->waitingS1 &&
                canTakeComponents(*warehouse, StationType::S1))
            {
                if (!notifyStation(semId, STATION_S1))
                {
                    unlockSemaphore(semId);
                    detachSharedMemory(warehouse);
                    return 1;
                }

                warehouse->waitingS1 = false;
            }

            // Powiadomienie stanowiska S2
            if (warehouse->waitingS2 &&
                canTakeComponents(*warehouse, StationType::S2))
            {
                if (!notifyStation(semId, STATION_S2))
                {
                    unlockSemaphore(semId);
                    detachSharedMemory(warehouse);
                    return 1;
                }

                warehouse->waitingS2 = false;
            }
        }
        else
        {
            std::cout << "Odrzucono dostawe podzespolu P"
                    << static_cast<int>(componentType) << std::endl;
        }

        // Zwolnienie semafora magazynu
        if (!unlockSemaphore(semId))
        {
            detachSharedMemory(warehouse);
            return 1;
        }
    }

    // Odlaczenie pamieci dzielonej
    if (!detachSharedMemory(warehouse))
    {
        return 1;
    }

    return 0;
}