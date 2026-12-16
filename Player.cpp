#include "Player.h"
#include <iostream>

void Player::Create(std::unique_ptr<NPC> character) {
    currentCharacter = std::move(character);
    if (currentCharacter) {
        currentCharacter->Create();
    }
}

NPC* Player::GetCharacter() {
    return currentCharacter.get();
}

void Player::GetInfo() {
    if (currentCharacter) {
        currentCharacter->GetInfo();
    }
    else {
        std::cout << "Персонаж не создан\n";
    }
}
