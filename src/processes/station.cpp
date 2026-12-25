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

int main(int argc, char* argv[])
{
    // Sprawdzenie liczby argumentow
    if (argc != 4)
    {
        std::cerr << "Uzycie: ./build/station <typ stanowiska> "
                  << "<ID pamieci dzielonej> <ID semafora>\n";
        return 1;
    }

    std::string input = argv[1];

    // Sprawdzenie typu stanowiska
    if (input.length() != 1 || input[0] < '1' || input[0] > '2')
    {
        std::cerr << "Blad: Niepoprawny typ stanowiska (1-2)\n";
        return 1;
    }

    StationType stationType = static_cast<StationType>(input[0] - '0');

    int shmId;
    int semId;

    // Walidacja identyfikatorow IPC
    if (!parseIpcId(argv[2], shmId) || !parseIpcId(argv[3], semId))
    {
        std::cerr << "Blad: Niepoprawny identyfikator IPC\n";
        return 1;
    }

    Warehouse* warehouse = attachSharedMemory(shmId);

    if (warehouse == nullptr)
    {
        return 1;
    }

    // Informacje o procesie stanowiska
    std::cout << "Stanowisko S" << static_cast<int>(stationType)
              << " | PID: " << getpid()
              << " | PPID: " << getppid()
              << " | SHM ID: " << shmId
              << " | SEM ID: " << semId
              << std::endl;

    // Tymczasowa liczba prob produkcji
    const int productionAttempts = 8;
    int produced = 0;

    for (int i = 0; i < productionAttempts; i++)
    {
        // Tymczasowy odstep miedzy probami produkcji
        sleep(2);

        // Zajecie semafora magazynu
        if (!lockSemaphore(semId))
        {
            detachSharedMemory(warehouse);
            return 1;
        }

        // Proba pobrania kompletu podzespolow
        if (takeComponents(*warehouse, stationType))
        {
            produced++;

            std::cout << "Stanowisko S" << static_cast<int>(stationType)
                      << " pobralo podzespoly | Zajetosc: "
                      << warehouse->occupiedCapacity << "/"
                      << warehouse->capacity << std::endl;
        }
        else
        {
            std::cout << "Stanowisko S" << static_cast<int>(stationType)
                      << " | Brak kompletu podzespolow"
                      << std::endl;
        }

        // Zwolnienie semafora magazynu
        if (!unlockSemaphore(semId))
        {
            detachSharedMemory(warehouse);
            return 1;
        }
    }

    // Podsumowanie pracy stanowiska
    std::cout << "Stanowisko S" << static_cast<int>(stationType)
              << " | Wyprodukowano: " << produced
              << std::endl;

    // Odlaczenie pamieci dzielonej
    if (!detachSharedMemory(warehouse))
    {
        return 1;
    }

    return 0;
}