#pragma once

#include <string>
#include "Items/WeaponQuality.h"



struct Weapon
{
    std::string name{ "weapon" };
    unsigned int damage{ 1 };
    WeaponQuality  quality{ WeaponQuality::none };

    // Реализуем сравнение обычным методом 
    //bool isEqual(const Weapon& other) const;
    // Реализация через перегрузку оператора ==
    //axe.isEqual(axe2)
    bool operator==(const Weapon& other) const
    {
        return this->name == other.name && this->damage == other.damage && this->quality == other.quality;
    };
    bool operator!=(const Weapon& other) const
    {
        return !(*this == other);
    };
    bool operator<(const Weapon& other) const
    {
        if (damage != other.damage)
            return this->damage < other.damage;
        return this->quality < other.quality;
    };
    bool operator>(const Weapon& other) const
    {
        return other < *this;
    };
    bool operator<=(const Weapon& other) const
    {
        return !(other < *this);
    };
    bool operator>=(const Weapon& other) const
    {
        return !(*this < other);
    };

    // cout << (axe == axe2) << endl;
};
