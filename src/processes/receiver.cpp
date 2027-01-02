#include "ipc/sharedMemory.h"
#include "ipc/semaphores.h"
#include "conveyor/conveyor.h"
#include "truck/truck.h"
#include <random>
#include <iostream>
#include <sstream>
#include <unistd.h>

// Przejazd i rozladunek odbywaja sie poza blokada tasmy.
static void deliverLoad(Truck& truck, int seconds)
{
    std::cout << "Ciezarowka " << truck.id << " wyjezdza | Ladunek: "
              << truck.loadedProducts << "/" << truck.capacity
              << " | Czas trasy: " << seconds << " s" << std::endl;

    sleep(seconds);
    unloadTruck(truck);
    std::cout << "Ciezarowka " << truck.id << " wrocila" << std::endl;
}

// Odbiorca zdejmuje produkty w kolejnosci FIFO.
static bool receiveProducts(Conveyor& conveyor, int semId, Truck& truck)
{
    ProductType* products = getConveyorProducts(&conveyor);
    int received = 0;
    int trips = 0;
    std::mt19937 generator(getpid());
    std::uniform_int_distribution<int> tripTime(1, 3);

    while (true)
    {
        if (!lockConveyor(semId))
            return false;

        ProductType type;
        if (takeProduct(conveyor, products, type))
        {
            // Pelna ciezarowka wyjezdza przed kolejnym pobraniem.
            if (!loadProduct(truck))
            {
                std::cerr << "Blad zaladunku ciezarowki\n";
                unlockConveyor(semId);
                return false;
            }

            received++;
            std::cout << "Odbiorca pobral S" << static_cast<int>(type)
                      << " | Ladunek: " << truck.loadedProducts << "/" << truck.capacity
                      << " | Na tasmie: " << conveyor.count
                      << " | Masa: " << conveyor.currentWeight << std::endl;

            // S1 potrzebuje 6 jednostek, a S2 potrzebuje 8.
            bool ok = true;
            if (canAddProduct(conveyor, ProductType::S1))
                ok = notifyIfWaiting(semId, SPACE_S1, conveyor.waitingS1);

            if (ok && canAddProduct(conveyor, ProductType::S2))
                ok = notifyIfWaiting(semId, SPACE_S2, conveyor.waitingS2);

            if (!unlockConveyor(semId) || !ok)
                return false;

            if (isTruckFull(truck))
            {
                deliverLoad(truck, tripTime(generator));
                trips++;
            }
            continue;
        }

        // Konczymy dopiero po oproznieniu tasmy.
        if (conveyor.productionFinished)
        {
            if (!unlockConveyor(semId))
                return false;
            // Tymczasowa zasada do czasu wdrozenia polecen dyrektora.
            if (truck.loadedProducts > 0)
            {
                std::cout << "Koniec produkcji - ostatni niepelny kurs" << std::endl;
                deliverLoad(truck, tripTime(generator));
                trips++;
            }

            std::cout << "Odbiorca | Odebrano: " << received
                      << " | Kursy: " << trips << std::endl;
            return true;
        }

        conveyor.receiverWaiting = true;
        if (!unlockConveyor(semId))
            return false;
        if (!waitForEvent(semId, PRODUCT_READY))
            return false;
    }
}

static bool parseNonNegativeInt(const char* input, int& id)
{
    std::istringstream stream(input);
    char extra;
    return (stream >> id) && !(stream >> extra) && id >= 0;
}

int main(int argc, char* argv[])
{
    int conveyorShmId, semId, capacity;
    if (argc != 4 || !parseNonNegativeInt(argv[1], conveyorShmId) ||
        !parseNonNegativeInt(argv[2], semId) || !parseNonNegativeInt(argv[3], capacity) || capacity == 0)
    {
        std::cerr << "Uzycie: ./build/receiver <ID tasmy> <ID semaforow> <ladownosc>\n";
        return 1;
    }

    Conveyor* conveyor = attachConveyorMemory(conveyorShmId);
    if (!conveyor)
        return 1;

    Truck truck{1, capacity, 0};
    bool ok = receiveProducts(*conveyor, semId, truck);
    if (!detachSharedMemory(conveyor))
        ok = false;

    return ok ? 0 : 1;
}