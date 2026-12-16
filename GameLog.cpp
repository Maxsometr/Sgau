#include "Game/GameLog.h"
#include <iostream>

void GameLog::OnLvlUp(const std::string& name, int lvl)
{
    std::cout << "[LOG] Игрок " << name << " достиг уровня " << lvl << std::endl;
}
