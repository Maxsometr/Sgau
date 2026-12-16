#pragma once
#include <string>

class IGameEventListener
{
public:
    virtual void OnLvlUp(const std::string& name, int lvl) = 0;
    virtual ~IGameEventListener() = default;
};
