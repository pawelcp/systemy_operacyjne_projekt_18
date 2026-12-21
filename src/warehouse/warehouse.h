#pragma once
#include "component.h"

// Stan magazynu przechowywany w pamieci dzielonej
struct Warehouse
{
    int capacity;          // Maksymalna pojemnosc magazynu
    int occupiedCapacity;  // Aktualnie zajete miejsce
    int components[4];     // Liczba podzespolow P1, P2, P3, P4
};

bool canAddComponent(const Warehouse& warehouse, ComponentType type);

bool addComponent(Warehouse& warehouse, ComponentType type);