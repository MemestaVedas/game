#include "AIPlayer.hpp"
#include <cmath>

AIPlayer::AIPlayer(sf::Color color, sf::Vector2f startPos, Player* targetPlayer)
    : Player(color, startPos), target(targetPlayer) {
}

void AIPlayer::update(float deltaTime) {
    // AI makes decisions periodically
    decisionTimer += deltaTime;
    if (decisionTimer >= decisionInterval) {
        decisionTimer = 0.0f;
        makeDecision();
    }
    
    // Update dash away cooldown
    if (dashAwayTimer > 0.0f) {
        dashAwayTimer -= deltaTime;
    }
    
    // Call parent update
    Player::update(deltaTime);
}

void AIPlayer::handleInput() {
    // Reset horizontal velocity if not dashing or in hitstun
    if (state != PlayerState::DASHING && state != PlayerState::HITSTUN) {
        velocity.x = 0.0f;
    }
    
    // Execute decisions
    if (wantsToMoveLeft) {
        moveLeft();
    }
    if (wantsToMoveRight) {
        moveRight();
    }
    if (wantsToJump) {
        jump();
        wantsToJump = false;  // Reset after jump
    }
    if (wantsToAttack) {
        attack();
        wantsToAttack = false;  // Reset after attack
    }
    if (wantsToAttackUp) {
        attackUp();
        wantsToAttackUp = false;
    }
    if (wantsToAttackDown) {
        attackDown();
        wantsToAttackDown = false;
    }
    if (wantsToDash) {
        dash();
        wantsToDash = false;  // Reset after dash
    }
}

void AIPlayer::makeDecision() {
    if (!target || target->isDead()) return;
    
    float distance = getDistanceToTarget();
    sf::Vector2f myPos = getPosition();
    sf::Vector2f targetPos = target->getPosition();
    
    // Reset intentions
    wantsToMoveLeft = false;
    wantsToMoveRight = false;
    wantsToJump = false;
    wantsToAttack = false;
    wantsToDash = false;
    wantsToAttackUp = false;
    wantsToAttackDown = false;
    
    // If in hitstun, don't make new decisions
    if (state == PlayerState::HITSTUN) return;
    
    // Check if target is attacking and we're in range - try to dash away
    if (target->isAttacking() && distance < attackRange + 50.0f && dashAwayTimer <= 0.0f) {
        if (dashCooldown <= 0.0f) {
            // Dash away from player
            if (targetPos.x > myPos.x) {
                facing = FacingDirection::LEFT;  // Face away
            } else {
                facing = FacingDirection::RIGHT;
            }
            wantsToDash = true;
            dashAwayTimer = dashAwayCooldown;
            return;
        }
    }
    
    // If close enough to attack
    if (distance < attackRange) {
        // Face the target
        if (targetPos.x > myPos.x) {
            facing = FacingDirection::RIGHT;
        } else {
            facing = FacingDirection::LEFT;
        }
        
        // Attack if not on cooldown
        if (state != PlayerState::ATTACKING) {
            float dy = targetPos.y - myPos.y;
            if (dy < -40.0f) {
                wantsToAttackUp = true;
            } else if (dy > 40.0f && !isGrounded) {
                wantsToAttackDown = true;
            } else {
                wantsToAttack = true;
            }
        }
        return;
    }
    
    // Move toward target
    if (targetPos.x > myPos.x) {
        wantsToMoveRight = true;
    } else {
        wantsToMoveLeft = true;
    }
    
    // Occasionally jump to be less predictable or if target is above
    if (targetPos.y < myPos.y - 50.0f && isGrounded) {
        wantsToJump = true;
    } else if (isGrounded && rand() % 100 < 5) {  // 5% chance to jump randomly
        wantsToJump = true;
    }
    
    // Dash toward player if far away and dash is available
    if (distance > preferredDistance && dashCooldown <= 0.0f && dashAwayTimer <= 0.0f) {
        if (rand() % 100 < 10) {  // 10% chance to dash
            // Face the target before dashing
            if (targetPos.x > myPos.x) {
                facing = FacingDirection::RIGHT;
            } else {
                facing = FacingDirection::LEFT;
            }
            wantsToDash = true;
        }
    }
}

float AIPlayer::getDistanceToTarget() const {
    if (!target) return 999999.0f;
    sf::Vector2f myPos = getPosition();
    sf::Vector2f targetPos = target->getPosition();
    return std::sqrt(std::pow(targetPos.x - myPos.x, 2) + std::pow(targetPos.y - myPos.y, 2));
}
