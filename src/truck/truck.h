#pragma once

struct Truck
{
    int id;              // Numer ciezarowki
    int capacity;        // Maksymalna liczba produktow L
    int loadedProducts;  // Aktualna liczba zaladowanych produktow
};

// Sprawdzenie czy ciezarowka jest pelna
bool isTruckFull(const Truck& truck);

// Zaladowanie pojedynczego produktu
bool loadProduct(Truck& truck);

// Rozladowanie ciezarowki
void unloadTruck(Truck& truck);