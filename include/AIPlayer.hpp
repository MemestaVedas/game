#pragma once

#include "Player.hpp"
#include <SFML/System/Clock.hpp>

class AIPlayer : public Player {
public:
    AIPlayer(sf::Color color, sf::Vector2f startPos, Player* target);
    
    void handleInput() override;
    void update(float deltaTime) override;

private:
    Player* target;
    
    // AI behavior timers
    float decisionTimer = 0.0f;
    float decisionInterval = 0.1f;  // How often AI makes decisions
    
    // AI state
    float attackRange = 80.0f;
    float preferredDistance = 100.0f;
    float dashAwayTimer = 0.0f;
    float dashAwayCooldown = 2.0f;
    
    // Current intentions
    bool wantsToMoveLeft = false;
    bool wantsToMoveRight = false;
    bool wantsToJump = false;
    bool wantsToAttack = false;
    bool wantsToDash = false;
    
    void makeDecision();
    float getDistanceToTarget() const;
};
