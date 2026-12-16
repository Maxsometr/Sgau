#include "Game/GameStatistics.h"
#include <iostream>

void GameStatistics::OnLvlUp(const std::string&, int)
{
    totalLevelsGained++;
};

void GameStatistics::Show() const
{
    std::cout << "Общее количество уровней: " << totalLevelsGained << std::endl;
};
