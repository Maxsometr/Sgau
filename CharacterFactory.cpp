#include "Characters/CharacterFactory.h"
#include "Characters/Warrior.h"
#include "Characters/Wizard.h"
#include "Characters/Paladin.h"

std::unique_ptr<NPC> CreateCharacter(PlayerClass pClass)
{
    switch (pClass)
    {
    case PlayerClass::warrior:
        return std::make_unique<Warrior>();
    case PlayerClass::wizard:
        return std::make_unique<Wizard>();
    case PlayerClass::paladin:
        return std::make_unique<Paladin>();
    default:
        return nullptr;
    }
}
