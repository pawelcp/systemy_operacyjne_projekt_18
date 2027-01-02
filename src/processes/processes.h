#pragma once

#include "warehouse/warehouse.h"
#include "conveyor/conveyor.h"

int runProcesses(int shmId, int semId, Warehouse& warehouse,
                 int conveyorShmId, Conveyor& conveyor, int truckCapacity);