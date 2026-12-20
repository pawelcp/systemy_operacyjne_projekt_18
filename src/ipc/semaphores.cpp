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
    int semId = semget(IPC_PRIVATE, 1, 0600);

    if (semId == -1)
    {
        perror("semget");
        return -1;
    }

    union semun argument{};
    argument.val = 1;

    if (semctl(semId, 0, SETVAL, argument) == -1)
    {
        perror("semctl SETVAL");

        // Usuniecie zbioru po nieudanej inicjalizacji
        removeSemaphore(semId);
        return -1;
    }

    return semId;
}

bool removeSemaphore(int semId)
{
    // Usuniecie zbioru semaforow
    if (semctl(semId, 0, IPC_RMID) == -1)
    {
        perror("semctl IPC_RMID");
        return false;
    }

    return true;
}

// Wykonanie operacji na semaforze
static bool changeSemaphore(int semId, short value)
{
    struct sembuf operation{};

    operation.sem_num = 0; // Pierwszy semafor w zbiorze
    operation.sem_op = value;
    operation.sem_flg = 0; // Brak dodatkowych flag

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

bool lockSemaphore(int semId)
{
    return changeSemaphore(semId, -1);
}

bool unlockSemaphore(int semId)
{
    return changeSemaphore(semId, 1);
}