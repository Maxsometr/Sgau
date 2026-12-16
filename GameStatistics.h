#pragma once
#include "Game/IGameEventListener.h"

class GameStatistics : public IGameEventListener
{
private:
    unsigned int totalLevelsGained = 0; // общее кол-во лвл за сессию
public:
    void OnLvlUp(const std::string& name, int lvl) override;
    void Show() const;
};
