#include "ipc/sharedMemory.h"
#include "ipc/semaphores.h"
#include "conveyor/conveyor.h"
#include <iostream>
#include <sstream>
#include <unistd.h>

// Odbiorca zdejmuje produkty w kolejnosci FIFO.
static bool receiveProducts(Conveyor& conveyor, int semId)
{
    ProductType* products = getConveyorProducts(&conveyor);
    int received = 0;

    while (true)
    {
        if (!lockConveyor(semId))
            return false;

        ProductType type;
        if (takeProduct(conveyor, products, type))
        {
            received++;
            std::cout << "Odbiorca pobral S" << static_cast<int>(type)
                      << " | Na tasmie: " << conveyor.count
                      << " | Masa: " << conveyor.currentWeight << std::endl;

            // S1 potrzebuje 6 jednostek, a S2 potrzebuje 8.
            bool ok = true;
            if (canAddProduct(conveyor, ProductType::S1))
                ok = notifyIfWaiting(semId, SPACE_S1, conveyor.waitingS1);

            if (ok && canAddProduct(conveyor, ProductType::S2))
                ok = notifyIfWaiting(semId, SPACE_S2, conveyor.waitingS2);

            if (!unlockConveyor(semId) || !ok)
                return false;

            // Tymczasowa symulacja zaladunku poza sekcja krytyczna
            sleep(1);
            continue;
        }

        // Konczymy dopiero po oproznieniu tasmy.
        if (conveyor.productionFinished)
        {
            if (!unlockConveyor(semId))
                return false;
            std::cout << "Odbiorca | Odebrano: " << received << std::endl;
            return true;
        }

        conveyor.receiverWaiting = true;
        if (!unlockConveyor(semId))
            return false;
        if (!waitForEvent(semId, PRODUCT_READY))
            return false;
    }
}

static bool parseId(const char* input, int& id)
{
    std::istringstream stream(input);
    char extra;
    return (stream >> id) && !(stream >> extra) && id >= 0;
}

int main(int argc, char* argv[])
{
    int conveyorShmId, semId;
    if (argc != 3 || !parseId(argv[1], conveyorShmId) || !parseId(argv[2], semId))
    {
        std::cerr << "Uzycie: ./build/receiver <ID tasmy> <ID semaforow>\n";
        return 1;
    }

    Conveyor* conveyor = attachConveyorMemory(conveyorShmId);
    if (!conveyor)
        return 1;

    bool ok = receiveProducts(*conveyor, semId);
    if (!detachSharedMemory(conveyor))
        ok = false;

    return ok ? 0 : 1;
}