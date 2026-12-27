#pragma once

#include "product.h"

struct Conveyor
{
    int capacity;       // Maksymalna liczba produktow K
    int maxWeight;      // Maksymalny udzwig M
    int currentWeight;  // Aktualna masa produktow

    int head;           // Indeks nastepnego produktu do pobrania
    int tail;           // Indeks nastepnego miejsca do wstawienia
    int count;          // Aktualna liczba produktow
};

// Sprawdzenie mozliwosci dodania produktu
bool canAddProduct(const Conveyor& conveyor, ProductType type);

// Dodanie produktu na tasme
bool addProduct(Conveyor& conveyor, ProductType* products,
                ProductType type);

// Pobranie produktu z tasmy
// Nie chcemy edytowac tasmy podczas pobierania produktu
bool takeProduct(Conveyor& conveyor, const ProductType* products,
                 ProductType& type);