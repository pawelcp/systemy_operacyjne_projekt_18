#include "sharedMemory.h"
#include <sys/ipc.h>
#include <sys/shm.h>
#include <cstdio>

int createSharedMemory()
{
    // Utworzenie segmentu z prawami odczytu i zapisu dla wlasciciela
    int shmId = shmget(IPC_PRIVATE, sizeof(Warehouse), 0600);

    if (shmId == -1)
    {
        perror("shmget");
        return -1;
    }

    return shmId;
}

Warehouse* attachSharedMemory(int shmId)
{
    // Podlaczenie segmentu pamieci dzielonej
    void* address = shmat(shmId, nullptr, 0);

    if (address == reinterpret_cast<void*>(-1))
    {
        perror("shmat");
        return nullptr;
    }

    // Konwersja adresu na wskaznik do struktury magazynu
    return static_cast<Warehouse*>(address);
}

bool detachSharedMemory(Warehouse* warehouse)
{
    // Odlaczenie segmentu od aktualnego procesu
    if (shmdt(warehouse) == -1)
    {
        perror("shmdt");
        return false;
    }

    return true;
}

bool removeSharedMemory(int shmId)
{
    // Oznaczenie segmentu do usuniecia
    if (shmctl(shmId, IPC_RMID, nullptr) == -1)
    {
        perror("shmctl");
        return false;
    }

    return true;
}