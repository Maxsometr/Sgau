#include "NPC.h"

void NPC::GetInfo() {
    std::cout << "имя: " << name << "\n";
    std::cout << "здоровье: " << health << "\n";
    std::cout << "урон: " << damage << "\n";
    std::cout << "уровень: " << lvl << "\n";
    std::cout << "броня: " << armor << "\n";
}

void NPC::Create() {
    isEnemy = false;
}

void NPC::LvlUp() {
    std::cout << name << " получил новый уровень\n";
    lvl++;
    Relaculate();
}

void NPC::Relaculate() {
    damage += static_cast<unsigned int>(1 + lvl * 0.1);
    health += static_cast<unsigned int>(1 + lvl * 0.1);
    armor += static_cast<unsigned int>(1 + lvl * 0.1);
}
