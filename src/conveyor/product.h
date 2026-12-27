#pragma once

// Typ gotowego produktu
enum class ProductType
{
    S1 = 1,
    S2 = 2
};

// Masa gotowego produktu
inline int getProductWeight(ProductType type)
{
    switch (type)
    {
        case ProductType::S1:
            return 6;

        case ProductType::S2:
            return 8;
    }

    return 0;
}