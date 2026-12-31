#include "truck.h"

bool isTruckFull(const Truck& truck)
{
    return truck.loadedProducts >= truck.capacity;
}

bool loadProduct(Truck& truck)
{
    // Sprawdzenie dostepnego miejsca
    if (isTruckFull(truck))
    {
        return false;
    }

    // Zaladowanie produktu
    truck.loadedProducts++;

    return true;
}

void unloadTruck(Truck& truck)
{
    // Rozladowanie wszystkich produktow u odbiorcy
    truck.loadedProducts = 0;
}