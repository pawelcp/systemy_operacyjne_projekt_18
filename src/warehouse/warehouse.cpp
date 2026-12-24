#include "warehouse.h"
#include <algorithm>

// Obliczenie miejsca potrzebnego na brakujace podzespoly 5p1 2p3
static int getMissingSpace(const Warehouse& warehouse,
                           ComponentType first,
                           ComponentType second,
                           ComponentType third)
{
    int missingSpace = 0;

    ComponentType required[] = {first, second, third};

    for (ComponentType type : required)
    {
        int index = static_cast<int>(type) - 1;

        if (warehouse.components[index] == 0)
        {
            missingSpace += getComponentSize(type);
        }
    }

    return missingSpace;
}

bool canAddComponent(const Warehouse& warehouse, ComponentType type)
{
    int componentSize = getComponentSize(type);

    if (componentSize > warehouse.capacity - warehouse.occupiedCapacity)
    {
        return false;
    }

    Warehouse simulatedWarehouse = warehouse;

    int index = static_cast<int>(type) - 1;

    // Symulacja dodania podzespolu
    simulatedWarehouse.components[index]++;
    simulatedWarehouse.occupiedCapacity += componentSize;

    int freeSpace = simulatedWarehouse.capacity
                  - simulatedWarehouse.occupiedCapacity;

    int missingSpaceS1 = getMissingSpace(
        simulatedWarehouse,
        ComponentType::P1,
        ComponentType::P2,
        ComponentType::P3
    );

    int missingSpaceS2 = getMissingSpace(
        simulatedWarehouse,
        ComponentType::P2,
        ComponentType::P3,
        ComponentType::P4
    );

    // Zachowanie mozliwosci skompletowania przynajmniej jednego produktu
    return freeSpace >= std::min(missingSpaceS1, missingSpaceS2);
}

bool addComponent(Warehouse& warehouse, ComponentType type)
{
    // Sprawdzenie mozliwosci przyjecia dostawy
    if (!canAddComponent(warehouse, type))
    {
        return false;
    }

    int index = static_cast<int>(type) - 1;

    warehouse.components[index]++;
    warehouse.occupiedCapacity += getComponentSize(type);

    return true;
}

bool canTakeComponents(const Warehouse& warehouse, StationType station)
{
    switch (station)
    {
        case StationType::S1:
            return getMissingSpace(
                warehouse,
                ComponentType::P1,
                ComponentType::P2,
                ComponentType::P3
            ) == 0;

        case StationType::S2:
            return getMissingSpace(
                warehouse,
                ComponentType::P2,
                ComponentType::P3,
                ComponentType::P4
            ) == 0;
    }

    return false;
}

bool takeComponents(Warehouse& warehouse, StationType station)
{
    if (!canTakeComponents(warehouse, station))
    {
        return false;
    }

    // Podzespoly wspolne dla obu stanowisk
    warehouse.components[1]--; // P2
    warehouse.components[2]--; // P3

    warehouse.occupiedCapacity -= getComponentSize(ComponentType::P2);
    warehouse.occupiedCapacity -= getComponentSize(ComponentType::P3);

    // Pobranie podzespolu charakterystycznego dla stanowiska
    if (station == StationType::S1)
    {
        warehouse.components[0]--; // P1
        warehouse.occupiedCapacity -= getComponentSize(ComponentType::P1);
    }
    else
    {
        warehouse.components[3]--; // P4
        warehouse.occupiedCapacity -= getComponentSize(ComponentType::P4);
    }

    return true;
}