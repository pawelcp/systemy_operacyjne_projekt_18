#pragma once

#include "warehouse/warehouse.h"

int createSharedMemory();

Warehouse* attachSharedMemory(int shmId);

bool detachSharedMemory(Warehouse* warehouse);

bool removeSharedMemory(int shmId);