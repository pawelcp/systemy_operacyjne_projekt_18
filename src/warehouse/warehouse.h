#pragma once

#include "component.h"
#include "station.h"

struct Warehouse
{
    int capacity;
    int occupiedCapacity;
    int components[4];

    bool waitingS1;
    bool waitingS2;

    bool deliveriesFinished;
};

// Sprawdzenie mozliwosci przyjecia podzespolu
bool canAddComponent(const Warehouse& warehouse, ComponentType type);

// Dodanie podzespolu do magazynu
bool addComponent(Warehouse& warehouse, ComponentType type);

// Sprawdzenie dostepnosci kompletu podzespolow
bool canTakeComponents(const Warehouse& warehouse, StationType station);

// Pobranie kompletu podzespolow do produkcji
bool takeComponents(Warehouse& warehouse, StationType station);