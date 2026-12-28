#pragma once

#include "warehouse/warehouse.h"
#include "conveyor/conveyor.h"

// Pamiec dzielona magazynu
int createSharedMemory();

Warehouse* attachSharedMemory(int shmId);

// Pamiec dzielona tasmy
int createConveyorMemory(int capacity);

Conveyor* attachConveyorMemory(int shmId);

ProductType* getConveyorProducts(Conveyor* conveyor);

// Wspolne operacje na pamieci dzielonej
bool detachSharedMemory(void* address);

bool removeSharedMemory(int shmId);