#include "conveyor.h"

bool canAddProduct(const Conveyor& conveyor, ProductType type)
{
    // Sprawdzenie limitu liczby produktow
    if (conveyor.count >= conveyor.capacity)
    {
        return false;
    }

    // Sprawdzenie maksymalnego udzwigu tasmy
    int weight = getProductWeight(type);

    if (weight > conveyor.maxWeight - conveyor.currentWeight)
    {
        return false;
    }

    return true;
}

bool addProduct(Conveyor& conveyor, ProductType* products,
                ProductType type)
{
    // Sprawdzenie dostepnego miejsca na tasmie
    if (!canAddProduct(conveyor, type))
    {
        return false;
    }

    // Umieszczenie produktu na tasmie
    products[conveyor.tail] = type;

    // Przesuniecie indeksu zapisu
    conveyor.tail = (conveyor.tail + 1) % conveyor.capacity;

    // Aktualizacja stanu tasmy
    conveyor.count++;
    conveyor.currentWeight += getProductWeight(type);

    return true;
}

bool takeProduct(Conveyor& conveyor, const ProductType* products,
                 ProductType& type)
{
    // Sprawdzenie czy tasma jest pusta
    if (conveyor.count == 0)
    {
        return false;
    }

    // Pobranie najstarszego produktu
    type = products[conveyor.head];

    // Przesuniecie indeksu odczytu
    conveyor.head = (conveyor.head + 1) % conveyor.capacity;

    // Aktualizacja stanu tasmy
    conveyor.count--;
    conveyor.currentWeight -= getProductWeight(type);

    return true;
}