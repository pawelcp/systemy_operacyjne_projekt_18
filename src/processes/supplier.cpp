#include <iostream>
#include <unistd.h>
#include <string>
#include <sstream>
#include "warehouse/component.h"
#include "ipc/sharedMemory.h"

int main(int argc, char* argv[])
{
    // Sprawdzenie liczby argumentow
    if (argc != 3)
    {
        std::cerr << "Uzycie: ./build/supplier <typ podzespolu> <ID pamieci dzielonej>\n";
        return 1;
    }

    std::string input = argv[1];
    std::string sharedMemoryId = argv[2];

    // Sprawdzenie poprawnosci typu podzespolu
    if (input.length() != 1 || input[0] < '1' || input[0] > '4')
    {
        std::cerr << "Blad: Niepoprawny typ podzespolu (1-4)\n";
        return 1;
    }

    // Konwersja znaku na typ podzespolu
    ComponentType componentType = static_cast<ComponentType>(input[0] - '0');

    // Konwersja i walidacja ID pamieci dzielonej
    std::istringstream stream(sharedMemoryId);

    int shmId;
    char extra;

    if (!(stream >> shmId) || (stream >> extra) || shmId < 0)
    {
        std::cerr << "Blad: Niepoprawne ID pamieci dzielonej\n";
        return 1;
    }

    // Podlaczenie pamieci dzielonej magazynu
    Warehouse* warehouse = attachSharedMemory(shmId);

    if (warehouse == nullptr)
    {
        return 1;
    }

    // Odczyt danych ze wspolnego magazynu
    std::cout << "Dostawca P" << static_cast<int>(componentType)
              << " | PID: " << getpid()
              << " | PPID: " << getppid()
              << " | SHM ID: " << shmId
              << " | Pojemnosc magazynu: " << warehouse->capacity
              << std::endl;

    // Tymczasowa symulacja pracy dostawcy
    sleep(3);

    // Odlaczenie pamieci dzielonej
    if (!detachSharedMemory(warehouse))
    {
        return 1;
    }

    return 0;
}