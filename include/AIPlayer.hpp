#pragma once

#include "Player.hpp"

class AIPlayer : public Player {
public:
    AIPlayer(sf::Color color, sf::Vector2f startPos, Player* target);
    
    void handleInput() override;
    void update(float deltaTime) override;

private:
    Player* target;
    
    // AI behavior timers
    float decisionTimer = 0.0f;
    float decisionInterval = 0.08f;  // Slightly faster decisions
    
    // AI state
    float attackRange = 80.0f;
    float preferredDistance = 120.0f;
    float dashAwayTimer = 0.0f;
    float dashAwayCooldown = 1.5f;
    
    // Current intentions
    bool wantsToMoveLeft = false;
    bool wantsToMoveRight = false;
    bool wantsToJump = false;
    bool wantsToAttack = false;
    bool wantsToDash = false;
    bool wantsToAttackUp = false;
    bool wantsToAttackDown = false;
    bool wantsToBlock = false;
    bool wantsToCastSpell = false;
    bool wantsToHeal = false;
    
    // AI intelligence
    float comboChance = 0.65f;       // Chance to continue combo
    float parryReactionTime = 0.12f; // How fast AI reacts to attacks for parry
    float parryChance = 0.25f;       // Chance AI attempts parry when it could
    float spellChance = 0.15f;       // Chance to use spell when available
    float healThreshold = 0.35f;     // Heal when below this HP percentage
    
    void makeDecision();
    float getDistanceToTarget() const;
    float getHorizontalDistance() const;
    float getVerticalDistance() const;
};
