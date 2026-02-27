#pragma once

#include "Player.hpp"

class HumanPlayer : public Player {
public:
    HumanPlayer(sf::Color color, sf::Vector2f startPos);
    
    void handleInput() override;
};
