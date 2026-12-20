#pragma once

// Typy podzespolow wykorzystywanych w montowni
enum class ComponentType
{
    P1 = 1,
    P2 = 2,
    P3 = 3,
    P4 = 4
};

// Liczba jednostek magazynowych zajmowanych przez podzespol
inline int getComponentSize(ComponentType type)
{
    switch (type)
    {
        case ComponentType::P1:
            return 1;

        case ComponentType::P2:
            return 2;

        case ComponentType::P3:
        case ComponentType::P4:
            return 3;
    }

    return 0;
}