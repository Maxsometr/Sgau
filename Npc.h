#pragma once
#include <iostream>
#include <string>

class NPC {
protected:
    std::string name{ "npc" };
    unsigned int damage{ 2 };
    unsigned int health{ 5 };
    short lvl{ 1 };
    unsigned int armor{ 2 };
private:
    bool isEnemy{ true };
public:
    unsigned int GetDamage() const { return damage; }
    const std::string& GetName() const { return name; }
    unsigned int GetHealth() const { return health; }
    short GetLvl() const { return lvl; }
    unsigned int GetArmor() const { return armor; }

    void SetHealth(unsigned int h) { health = h; }

    virtual void GetInfo();
    virtual void Create();
    void LvlUp();
    void Relaculate();

    virtual ~NPC() = default;
};
