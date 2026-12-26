#pragma once

// Indeksy semaforow w zbiorze
enum SemaphoreIndex
{
    WAREHOUSE_MUTEX = 0,
    STATION_S1 = 1,
    STATION_S2 = 2,
    SEMAPHORE_COUNT = 3
};

int createSemaphore();

bool lockSemaphore(int semId);

bool unlockSemaphore(int semId);

bool waitForStation(int semId, SemaphoreIndex station);

bool notifyStation(int semId, SemaphoreIndex station);

bool removeSemaphore(int semId);