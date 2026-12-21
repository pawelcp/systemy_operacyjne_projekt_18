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