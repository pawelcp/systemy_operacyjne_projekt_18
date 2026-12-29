#pragma once

// Indeksy semaforow w zbiorze
enum SemaphoreIndex
{
    WAREHOUSE_MUTEX = 0,
    STATION_S1 = 1,
    STATION_S2 = 2,
    CONVEYOR_MUTEX = 3,
    SPACE_S1 = 4,
    SPACE_S2 = 5,
    PRODUCT_READY = 6,
    SEMAPHORE_COUNT = 7
};

int createSemaphore();

bool lockSemaphore(int semId);

bool unlockSemaphore(int semId);

bool waitForStation(int semId, SemaphoreIndex station);

bool notifyStation(int semId, SemaphoreIndex station);

bool removeSemaphore(int semId);

bool lockConveyor(int semId);

bool unlockConveyor(int semId);

// Powiadomienia dla procesow oczekujacych przy tasmie
bool waitForEvent(int semId, SemaphoreIndex event);

bool notifyIfWaiting(int semId, SemaphoreIndex event, bool& waiting);