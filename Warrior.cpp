#include "Warrior.h"
#include <iostream>

Warrior::Warrior() {
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(std::string n, unsigned int lvl) {
    damage = 20;
    health = 30;
    armor = 15;
    name = n;
    for (size_t i = 0; i < lvl; ++i) {
        LvlUp();
    }
}

void Warrior::Create() {
    std::cout << "Вы создали воина\nЗадайте имя игрока\n";
    std::cin >> name;
    GetInfo();
    GetWeapon();
}

void Warrior::GetInfo() {
    NPC::GetInfo();
    std::cout << "Персонаж: воин\n";
    std::cout << "сила: " << strength << "\n";
}

void Warrior::GetWeapon() {
    Weapon w;
    w.damage = 1;
    w.name = "кулаки";
    weapons.push_back(w);

    std::cout << name << " взял в руки оружие " << weapons[0].name << "\n";
    std::cout << "добавка к урону = " << weapons[0].damage << "\n";
}

Warrior::~Warrior() {
    std::cout << name << " пал смертью храбрых\n";
}
