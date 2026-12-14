#include <iostream>
#include <stdexcept>
#include "config.h"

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
        // obsluga bledu odczytu danych
        std::cerr << "Blad: " << error.what() << '\n';
        return 1;
    }

    return 0;
}