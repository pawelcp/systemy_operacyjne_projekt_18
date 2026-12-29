#include "semaphores.h"
#include <sys/ipc.h>
#include <sys/sem.h>
#include <cstdio>
#include <cerrno>

union semun
{
    int val;
    struct semid_ds* buf;
    unsigned short* array;
};

int createSemaphore()
{
    // Utworzenie zbioru semaforow
    int semId = semget(IPC_PRIVATE, SEMAPHORE_COUNT, 0600);

    if (semId == -1)
    {
        perror("semget");
        return -1;
    }

    // Poczatkowe wartosci semaforow
    unsigned short values[SEMAPHORE_COUNT] = {1, 0, 0, 1, 0, 0, 0};

    union semun argument{};
    argument.array = values;

    // Inicjalizacja wszystkich semaforow w zbiorze
    if (semctl(semId, 0, SETALL, argument) == -1)
    {
        perror("semctl SETALL");

        removeSemaphore(semId);
        return -1;
    }

    return semId;
}

bool removeSemaphore(int semId)
{
    // Usuniecie calego zbioru semaforow
    if (semctl(semId, 0, IPC_RMID) == -1)
    {
        perror("semctl IPC_RMID");
        return false;
    }

    return true;
}

// Wykonanie operacji na wybranym semaforze
static bool changeSemaphore(int semId, SemaphoreIndex index, short value)
{
    struct sembuf operation{};

    operation.sem_num = index;
    operation.sem_op = value;
    operation.sem_flg = 0;

    while (semop(semId, &operation, 1) == -1)
    {
        // Ponowienie operacji po przerwaniu przez sygnal
        if (errno == EINTR)
        {
            continue;
        }

        perror("semop");
        return false;
    }

    return true;
}

// Zajecie semafora magazynu
bool lockSemaphore(int semId)
{
    return changeSemaphore(semId, WAREHOUSE_MUTEX, -1);
}

// Zwolnienie semafora magazynu
bool unlockSemaphore(int semId)
{
    return changeSemaphore(semId, WAREHOUSE_MUTEX, 1);
}

// Oczekiwanie na powiadomienie
bool waitForStation(int semId, SemaphoreIndex station)
{
    return changeSemaphore(semId, station, -1);
}

// Powiadomienie stanowiska
bool notifyStation(int semId, SemaphoreIndex station)
{
    return changeSemaphore(semId, station, 1);
}

bool lockConveyor(int semId)
{
    return changeSemaphore(semId, CONVEYOR_MUTEX, -1);
}

bool unlockConveyor(int semId)
{
    return changeSemaphore(semId, CONVEYOR_MUTEX, 1);
}

bool waitForEvent(int semId, SemaphoreIndex event)
{
    return changeSemaphore(semId, event, -1);
}

// Wywolujemy pod blokada tasmy. Jedno zgloszenie = jedno powiadomienie.
bool notifyIfWaiting(int semId, SemaphoreIndex event, bool& waiting)
{
    if (!waiting)
        return true;

    if (!changeSemaphore(semId, event, 1))
        return false;

    waiting = false;
    return true;
}