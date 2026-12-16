#include <iostream>
#include <stdexcept>
#include "config/config.h"
#include "processes/processes.h"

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

    // Oproznienie bufora przed utworzeniem procesow
    std::cout.flush();

    // Uruchomienie dostawcow
    return runSuppliers();
}