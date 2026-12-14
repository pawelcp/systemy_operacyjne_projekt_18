#include <iostream>
#include "config.h"
#include <limits>
#include <string>
#include <stdexcept>
#include <sstream>


int readInt(const std::string& prompt, int minValue, int maxValue)
{
    while (true)
    {
        std::cout << prompt;

        std::string input;

        // Pobranie calej linii od uzytkownika
        if (!std::getline(std::cin, input))
        {
            throw std::runtime_error("Blad odczytu danych");
        }

        // Utworzenie strumienia z pobranego tekstu
        std::istringstream stream(input);

        int value;
        char extra;

        // Sprawdzenie liczby i dodatkowych znakow
        if (!(stream >> value) || (stream >> extra))
        {
            std::cout << "Blad: Podaj liczbe calkowita.\n";
            continue;
        }

        // Sprawdzenie dozwolonego zakresu
        if (value < minValue || value > maxValue)
        {
            std::cout << "Blad: Podaj liczbe z zakresu "
                      << minValue << " - " << maxValue << '\n';
            continue;
        }

        return value;
    }
}

void readConfig(Config& config)
{
    const int maxInt = std::numeric_limits<int>::max();

    // Magazyn musi pomiescic komplet podzespolow dla S2
    config.warehouseCapacity = readInt(
        "Podaj pojemnosc magazynu: ", 8, maxInt
    );

    // Ograniczenie zapobiegajace przepelnieniu przy mnozeniu przez 8
    config.conveyorCapacity = readInt(
        "Podaj maksymalna liczbe produktow na tasmie: ", 2, maxInt / 8
    );

    // Udzwig tasmy musi spelniac warunek 8 <= M < 8K
    config.conveyorMaxWeight = readInt(
        "Podaj maksymalny udzwig tasmy: ", 8, 8 * config.conveyorCapacity - 1
    );

    config.truckCapacity = readInt(
        "Podaj ladownosc ciezarowki: ", 1, maxInt
    );

    config.truckCount = readInt(
        "Podaj liczbe ciezarowek: ", 1, maxInt
    );
}

void printConfig(const Config& config)
{
    std::cout << "---------------------------------" << '\n';
    std::cout << "Konfiguracja symulacji:" << '\n';
    std::cout << "Pojemnosc magazynu: " << config.warehouseCapacity << '\n';
    std::cout << "Maksymalna liczba produktow na tasmie: " << config.conveyorCapacity << '\n';
    std::cout << "Maksymalny udzwig tasmy: " << config.conveyorMaxWeight << '\n';
    std::cout << "Ladownosc ciezarowki: " << config.truckCapacity << '\n';
    std::cout << "Liczba ciezarowek: " << config.truckCount << '\n';
    std::cout << "---------------------------------" << '\n';
}