#include "Paladin.h"
#include <iostream>

Paladin::Paladin() {
    intellect = 25;
    strength = 19;
    health = 25;
    damage = 25;
}

void Paladin::Create() {
    std::cout << "Вы создали паладина\nЗадайте имя игрока\n";
    std::cin >> name;
    GetInfo();
    GetWeapon();
    LearnSpell();
}

void Paladin::GetInfo() {
    NPC::GetInfo();
    std::cout << "интеллект: " << intellect << "\n";
}

Paladin::~Paladin() {
    std::cout << name << " отправляется к праотцам\n";
}
