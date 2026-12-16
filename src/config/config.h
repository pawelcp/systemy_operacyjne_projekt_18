#pragma once

struct Config
{
    int warehouseCapacity;  // P - pojemnosc magazynu
    int conveyorCapacity;   // K - maksymalna liczba produktow na tasmie
    int conveyorMaxWeight;  // M - maksymalny udzwig tasmy
    int truckCapacity;      // L - ladownosc ciezarowki w sztukach
    int truckCount;         // N - liczba ciezarowek
};

void readConfig(Config& config);
void printConfig(const Config& config);