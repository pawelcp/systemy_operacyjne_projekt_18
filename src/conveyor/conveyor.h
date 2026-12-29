#pragma once

#include "product.h"

struct Conveyor
{
    int capacity;       // Limit liczby produktow K
    int maxWeight;      // Udzwig M
    int currentWeight;
    int head;           // Nastepny odczyt
    int tail;           // Nastepny zapis
    int count;

    // Pola chronione przez CONVEYOR_MUTEX
    bool waitingS1;
    bool waitingS2;
    bool receiverWaiting;
    bool productionFinished;
};

bool canAddProduct(const Conveyor& conveyor, ProductType type);
bool addProduct(Conveyor& conveyor, ProductType* products, ProductType type);
bool takeProduct(Conveyor& conveyor, const ProductType* products, ProductType& type);