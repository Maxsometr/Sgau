#pragma once

#include <memory>
#include "Characters/NPC.h"
#include "Characters/PlayerClass.h"

std::unique_ptr<NPC> CreateCharacter(PlayerClass pClass);
