#include "sharedMemory.h"
#include <sys/ipc.h>
#include <sys/shm.h>
#include <cstdio>
#include <cstddef>
#include <limits>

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

int createConveyorMemory(int capacity)
{
    // Sprawdzenie poprawnosci pojemnosci
    if (capacity <= 0)
    {
        std::fprintf(stderr, "Niepoprawna pojemnosc tasmy\n");
        return -1;
    }

    // Zabezpieczenie przed przepelnieniem rozmiaru pamieci
    const std::size_t maxSize = std::numeric_limits<std::size_t>::max();

    if (static_cast<std::size_t>(capacity) >
        (maxSize - sizeof(Conveyor)) / sizeof(ProductType))
    {
        std::fprintf(stderr, "Zbyt duza pojemnosc tasmy\n");
        return -1;
    }

    // Rozmiar struktury tasmy oraz tablicy produktow
    std::size_t size = sizeof(Conveyor)
                     + capacity * sizeof(ProductType);

    // Utworzenie segmentu pamieci dzielonej
    int shmId = shmget(IPC_PRIVATE, size, 0600);

    if (shmId == -1)
    {
        perror("shmget conveyor");
        return -1;
    }

    return shmId;
}

ProductType* getConveyorProducts(Conveyor* conveyor)
{
    // Tablica produktow znajduje sie bezposrednio za struktura tasmy
    return reinterpret_cast<ProductType*>(conveyor + 1);
}

Conveyor* attachConveyorMemory(int shmId)
{
    // Podlaczenie segmentu pamieci dzielonej tasmy
    void* address = shmat(shmId, nullptr, 0);

    if (address == reinterpret_cast<void*>(-1))
    {
        perror("shmat conveyor");
        return nullptr;
    }

    // Konwersja adresu na wskaznik do struktury tasmy
    return static_cast<Conveyor*>(address);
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

bool detachSharedMemory(void* address)
{
    // Odlaczenie segmentu od aktualnego procesu
    if (shmdt(address) == -1)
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