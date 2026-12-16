#include <iostream>
#include <unistd.h>
#include <string>
#include "warehouse/component.h"

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Uzycie: ./supplier <typ podzespolu>\n";
        return 1;
    }

    std::string input = argv[1];

    // Sprawdzenie poprawnosci typu podzespolu
    if (input.length() != 1 || input[0] < '1' || input[0] > '4')
    {
        std::cerr << "Blad: Niepoprawny typ podzespolu (1-4)\n";
        return 1;
    }

// Konwersja znaku na typ podzespolu
ComponentType componentType = static_cast<ComponentType>(input[0] - '0');

    std::cout << "Dostawca P" << static_cast<int>(componentType)
            << " | PID: " << getpid()
            << " | PPID: " << getppid()
            << std::endl;

    sleep(3);

    return 0;
}