#include "Wizard.h"
#include <iostream>

Wizard::Wizard() {
    damage = 27;
    health = 21;
    armor = 10;
}

void Wizard::Create() {
    std::cout << "Вы создали волшебника\nЗадайте имя игрока\n";
    std::cin >> name;
    GetInfo();
    LearnSpell();
}

void Wizard::GetInfo() {
    NPC::GetInfo();
    std::cout << "Персонаж: маг\n";
    std::cout << "интеллект: " << intellect << "\n";
}

void Wizard::LearnSpell() {
    Spell s;
    s.damage = 2;
    s.name = "вспышка";
    spells.push_back(s);

    std::cout << name << " изучил заклинание " << spells[0].name << "\n";
    std::cout << "добавка к урону = " << spells[0].damage << "\n";
}

Wizard::~Wizard() {
    std::cout << name << " испускает дух\n";
}