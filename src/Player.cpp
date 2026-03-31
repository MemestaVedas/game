#include "Player.hpp"
#include <cmath>

Player::Player(sf::Color color, sf::Vector2f startPos) {
    // Setup visual representation
    shape.setSize(sf::Vector2f(40.0f, 60.0f));
    shape.setFillColor(color);
    shape.setOrigin(20.0f, 60.0f);  // Origin at bottom center
    shape.setPosition(startPos);
    
    // Setup attack visual (hidden by default)
    attackVisual.setSize(sf::Vector2f(60.0f, 30.0f));
    attackVisual.setFillColor(sf::Color(255, 255, 255, 150));
    attackVisual.setOrigin(0.0f, 15.0f);
    attackVisual.setPosition(startPos);
    
    // Setup eye (direction indicator)
    eye.setRadius(5.0f);
    eye.setFillColor(sf::Color::White);
    eye.setOrigin(5.0f, 5.0f);
    
    // Setup health bar
    healthBarBg.setSize(sf::Vector2f(40.0f, 6.0f));
    healthBarBg.setFillColor(sf::Color(50, 50, 50));
    healthBarBg.setOrigin(20.0f, 0.0f);
    
    healthBar.setSize(sf::Vector2f(40.0f, 6.0f));
    healthBar.setFillColor(sf::Color::Green);
    healthBar.setOrigin(20.0f, 0.0f);
}

void Player::update(float deltaTime) {
    desiredMoveX = 0.0f;
    handleInput();
    updateTimers(deltaTime);
    updatePhysics(deltaTime);
}

void Player::updateTimers(float deltaTime) {
    // Attack timer with startup/active/recovery windows and input queueing.
    if (state == PlayerState::ATTACKING) {
        attackElapsed += deltaTime;

        if (attackElapsed >= (attackStartupDuration + attackActiveDuration) && attackQueued) {
            AttackType next = queuedAttackType;
            attackQueued = false;
            queuedAttackType = AttackType::NONE;
            beginAttack(next == AttackType::NONE ? AttackType::NORMAL : next);
        } else if (attackElapsed >= attackDuration) {
            state = PlayerState::IDLE;
            currentAttackType = AttackType::NONE;
            attackDamage = 10;
            attackElapsed = 0.0f;
            attackQueued = false;
            queuedAttackType = AttackType::NONE;
        }
    }

    // Combo timer
    if (comboTimer > 0.0f) {
        comboTimer -= deltaTime;
        if (comboTimer <= 0.0f) {
            comboCount = 0;
            canCombo = false;
        }
    }
    
    // Dash timer
    if (dashTimer > 0.0f) {
        dashTimer -= deltaTime;
        if (dashTimer <= 0.0f) {
            state = PlayerState::IDLE;
            velocity.x = 0.0f;  // Stop dashing
        }
    }
    
    // Dash cooldown
    if (dashCooldown > 0.0f) {
        dashCooldown -= deltaTime;
    }
    
    // Invulnerability timer
    if (invulnerableTimer > 0.0f) {
        invulnerableTimer -= deltaTime;
    }
    
    // Hitstun timer
    if (hitstunTimer > 0.0f) {
        hitstunTimer -= deltaTime;
        if (hitstunTimer <= 0.0f) {
            state = PlayerState::IDLE;
        }
    }

    if (coyoteTimer > 0.0f) {
        coyoteTimer -= deltaTime;
    }

    if (jumpBufferTimer > 0.0f) {
        jumpBufferTimer -= deltaTime;
    }

    if (wallJumpLockTimer > 0.0f) {
        wallJumpLockTimer -= deltaTime;
    }
}

void Player::updatePhysics(float deltaTime) {
    const float targetVelocityX = desiredMoveX * speed;

    if (state != PlayerState::DASHING && state != PlayerState::HITSTUN) {
        const float accel = isGrounded ? groundAcceleration : airAcceleration;
        const float decel = isGrounded ? groundDeceleration : airDeceleration;

        if (std::abs(targetVelocityX) > 0.01f) {
            if (velocity.x < targetVelocityX) {
                velocity.x = std::min(targetVelocityX, velocity.x + accel * deltaTime);
            } else if (velocity.x > targetVelocityX) {
                velocity.x = std::max(targetVelocityX, velocity.x - accel * deltaTime);
            }
        } else {
            if (velocity.x > 0.0f) {
                velocity.x = std::max(0.0f, velocity.x - decel * deltaTime);
            } else if (velocity.x < 0.0f) {
                velocity.x = std::min(0.0f, velocity.x + decel * deltaTime);
            }
        }

        if (isGrounded && std::abs(velocity.x) > 25.0f) {
            state = PlayerState::RUNNING;
        } else if (isGrounded && state == PlayerState::RUNNING) {
            state = PlayerState::IDLE;
        }
    }

    // Apply gravity with variable jump and apex control.
    if (!isGrounded) {
        float gravityScale = 1.0f;
        if (velocity.y < -20.0f && !jumpHeld) {
            // Early release short-hop: pull the player down sooner.
            gravityScale = 1.7f;
        } else if (std::abs(velocity.y) < 70.0f) {
            // Slight float near apex for better air control readability.
            gravityScale = 0.82f;
        } else if (velocity.y > 160.0f) {
            gravityScale = 1.12f;
        }
        velocity.y += gravity * gravityScale * deltaTime;

        if ((isTouchingLeftWall || isTouchingRightWall) && velocity.y > 0.0f) {
            isWallSliding = true;
            state = PlayerState::WALLSLIDING;
            if (velocity.y > wallSlideGravity) {
                velocity.y = wallSlideGravity;
            }
        } else {
            isWallSliding = false;
        }
    } else {
        isWallSliding = false;
    }
    
    // Apply velocity
    shape.move(velocity * deltaTime);
    
    // Ground collision
    sf::Vector2f pos = shape.getPosition();
    if (pos.y >= groundY) {
        // Landing effect
        if (!wasGrounded && particles) {
            particles->spawnLandEffect(pos, shape.getFillColor());
        }
        
        pos.y = groundY;
        shape.setPosition(pos);
        velocity.y = 0.0f;
        isGrounded = true;
        isWallSliding = false;
        coyoteTimer = coyoteTime;
        
        if (state == PlayerState::JUMPING) {
            state = PlayerState::IDLE;
        }
    } else {
        isGrounded = false;
    }
    wasGrounded = isGrounded;

    if (jumpBufferTimer > 0.0f && (isGrounded || coyoteTimer > 0.0f)) {
        velocity.y = -jumpForce;
        isGrounded = false;
        coyoteTimer = 0.0f;
        jumpBufferTimer = 0.0f;
        state = PlayerState::JUMPING;
        if (particles) {
            particles->spawnJumpEffect(shape.getPosition(), shape.getFillColor());
        }
    }
    
    // Update attack visual position
    attackVisual.setPosition(pos);
    if (facing == FacingDirection::RIGHT) {
        attackVisual.setPosition(pos.x + 20.0f, pos.y - 30.0f);
    } else {
        attackVisual.setPosition(pos.x - 80.0f, pos.y - 30.0f);
    }
    
    // Update eye position (direction indicator)
    if (facing == FacingDirection::RIGHT) {
        eye.setPosition(pos.x + 12.0f, pos.y - 45.0f);
    } else {
        eye.setPosition(pos.x - 12.0f, pos.y - 45.0f);
    }
    
    // Update health bar position
    healthBarBg.setPosition(pos.x, pos.y - 75.0f);
    healthBar.setPosition(pos.x, pos.y - 75.0f);
    
    // Update health bar size based on health
    float healthPercent = health / static_cast<float>(maxHealth);
    healthBar.setScale(healthPercent, 1.0f);
    
    // Change health bar color based on health
    if (healthPercent > 0.6f) {
        healthBar.setFillColor(sf::Color::Green);
    } else if (healthPercent > 0.3f) {
        healthBar.setFillColor(sf::Color::Yellow);
    } else {
        healthBar.setFillColor(sf::Color::Red);
    }
}

void Player::moveLeft() {
    if (wallJumpLockTimer > 0.0f && velocity.x > 0.0f) {
        return;
    }
    if ((state == PlayerState::ATTACKING && !canCancelAttack()) ||
        state == PlayerState::DASHING || state == PlayerState::HITSTUN) {
        return;
    }
    
    facing = FacingDirection::LEFT;
    desiredMoveX = -1.0f;
    if (isGrounded && state != PlayerState::JUMPING) {
        state = PlayerState::RUNNING;
    }
}

void Player::moveRight() {
    if (wallJumpLockTimer > 0.0f && velocity.x < 0.0f) {
        return;
    }
    if ((state == PlayerState::ATTACKING && !canCancelAttack()) ||
        state == PlayerState::DASHING || state == PlayerState::HITSTUN) {
        return;
    }
    
    facing = FacingDirection::RIGHT;
    desiredMoveX = 1.0f;
    if (isGrounded && state != PlayerState::JUMPING) {
        state = PlayerState::RUNNING;
    }
}

void Player::jump() {
    if ((state == PlayerState::ATTACKING && !canCancelAttack()) ||
        state == PlayerState::DASHING || state == PlayerState::HITSTUN) {
        return;
    }

    if (isWallSliding) {
        wallJump();
        return;
    }
    
    if (isGrounded || coyoteTimer > 0.0f) {
        velocity.y = -jumpForce;
        isGrounded = false;
        coyoteTimer = 0.0f;
        state = PlayerState::JUMPING;
        
        // Spawn jump particles
        if (particles) {
            particles->spawnJumpEffect(shape.getPosition(), shape.getFillColor());
        }
    } else {
        jumpBufferTimer = jumpBufferTime;
    }
}

void Player::wallJump() {
    if (!isWallSliding) {
        return;
    }

    velocity.y = -jumpForce * 0.95f;
    velocity.x = isTouchingLeftWall ? speed * 0.85f : -speed * 0.85f;
    isWallSliding = false;
    coyoteTimer = 0.0f;
    wallJumpLockTimer = wallJumpLockDuration;
    state = PlayerState::JUMPING;

    if (particles) {
        particles->spawnJumpEffect(shape.getPosition(), shape.getFillColor());
    }
}

void Player::dash() {
    if ((state == PlayerState::ATTACKING && !canCancelAttack()) ||
        state == PlayerState::DASHING || state == PlayerState::HITSTUN) {
        return;
    }
    if (dashCooldown > 0.0f) return;
    
    state = PlayerState::DASHING;
    dashTimer = dashDuration;
    dashCooldown = dashCooldownDuration;
    
    if (facing == FacingDirection::RIGHT) {
        velocity.x = dashSpeed;
    } else {
        velocity.x = -dashSpeed;
    }
    velocity.y = 0.0f;  // Gravity doesn't affect dash
    
    // Spawn dash particles
    if (particles) {
        particles->spawnDashEffect(shape.getPosition(), facing, shape.getFillColor());
    }
}

void Player::attack() {
    if (state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;

    AttackType requested = AttackType::NORMAL;
    if (attackInputY > 0) {
        requested = AttackType::UP_SLASH;
    } else if (attackInputY < 0) {
        requested = AttackType::DOWN_SLASH;
    }

    if (state == PlayerState::ATTACKING) {
        attackQueued = true;
        queuedAttackType = requested;
        return;
    }

    beginAttack(requested);
}

void Player::attackUp() {
    if (state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;
    if (state == PlayerState::ATTACKING) {
        attackQueued = true;
        queuedAttackType = AttackType::UP_SLASH;
        return;
    }
    beginAttack(AttackType::UP_SLASH);
}

void Player::attackDown() {
    if (state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;
    if (state == PlayerState::ATTACKING) {
        attackQueued = true;
        queuedAttackType = AttackType::DOWN_SLASH;
        return;
    }
    beginAttack(AttackType::DOWN_SLASH);
}

void Player::takeDamage(int damage) {
    if (isInvulnerable()) return;
    
    health -= damage;
    if (health < 0) health = 0;
    
    // Spawn hit particles
    if (particles) {
        particles->spawnHitEffect(shape.getPosition(), shape.getFillColor());
    }
    
    // Enter hitstun
    state = PlayerState::HITSTUN;
    hitstunTimer = hitstunDuration;
    invulnerableTimer = 0.5f;  // Brief invulnerability
    
    // Knockback
    if (facing == FacingDirection::RIGHT) {
        velocity.x = -200.0f;
    } else {
        velocity.x = 200.0f;
    }
    velocity.y = -150.0f;
}

sf::FloatRect Player::getAttackHitbox() const {
    if (state != PlayerState::ATTACKING || !isAttackHitboxActive()) {
        return sf::FloatRect(0, 0, 0, 0);  // No hitbox when not attacking
    }

    const sf::Vector2f pos = shape.getPosition();

    if (currentAttackType == AttackType::UP_SLASH) {
        return sf::FloatRect(pos.x - 24.0f, pos.y - 100.0f, 48.0f, 62.0f);
    }

    if (currentAttackType == AttackType::DOWN_SLASH) {
        return sf::FloatRect(pos.x - 24.0f, pos.y - 12.0f, 48.0f, 58.0f);
    }

    float width = 64.0f + (comboCount * 8.0f);
    float height = 34.0f;
    float y = pos.y - 44.0f;
    float x = (facing == FacingDirection::RIGHT) ? pos.x + 10.0f : pos.x - (10.0f + width);
    return sf::FloatRect(x, y, width, height);
}

bool Player::consumeAttackLanded() {
    if (attackHitLanded) {
        return true;
    }
    attackHitLanded = true;
    return false;
}

bool Player::isAttackHitboxActive() const {
    if (state != PlayerState::ATTACKING) {
        return false;
    }
    const float activeStart = attackStartupDuration;
    const float activeEnd = attackStartupDuration + attackActiveDuration;
    return attackElapsed >= activeStart && attackElapsed <= activeEnd;
}

bool Player::canCancelAttack() const {
    if (state != PlayerState::ATTACKING) {
        return true;
    }
    const float cancelStart = attackStartupDuration + (attackActiveDuration * 0.6f);
    return attackElapsed >= cancelStart;
}

void Player::beginAttack(AttackType type) {
    if (type == AttackType::NORMAL) {
        if (comboTimer > 0.0f && comboCount > 0) {
            comboCount = (comboCount % 3) + 1;
        } else {
            comboCount = 1;
        }

        currentAttackType = AttackType::NORMAL;
        attackStartupDuration = 0.06f;
        attackActiveDuration = 0.09f;
        attackRecoveryDuration = 0.10f + (comboCount * 0.015f);
        attackDamage = 8 + (comboCount * 3);
    } else if (type == AttackType::UP_SLASH) {
        currentAttackType = AttackType::UP_SLASH;
        attackStartupDuration = 0.07f;
        attackActiveDuration = 0.10f;
        attackRecoveryDuration = 0.13f;
        attackDamage = 11;
        comboCount = 1;
        velocity.x *= 0.35f;
    } else {
        currentAttackType = AttackType::DOWN_SLASH;
        attackStartupDuration = 0.07f;
        attackActiveDuration = 0.10f;
        attackRecoveryDuration = 0.13f;
        attackDamage = 12;
        comboCount = 1;
        if (!isGrounded) {
            velocity.y = std::max(velocity.y, 180.0f);
        }
        velocity.x *= 0.35f;
    }

    attackDuration = attackStartupDuration + attackActiveDuration + attackRecoveryDuration;
    attackElapsed = 0.0f;
    comboTimer = comboWindow;
    canCombo = true;
    attackHitLanded = false;

    state = PlayerState::ATTACKING;
    if (currentAttackType == AttackType::NORMAL) {
        velocity.x = 0.0f;
    }
}

void Player::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    // Draw attack visual if attacking
    if (state == PlayerState::ATTACKING && isAttackHitboxActive()) {
        sf::RectangleShape debugAttack;
        sf::FloatRect atk = getAttackHitbox();
        debugAttack.setPosition(atk.left, atk.top);
        debugAttack.setSize(sf::Vector2f(atk.width, atk.height));

        if (currentAttackType == AttackType::UP_SLASH) {
            debugAttack.setFillColor(sf::Color(120, 210, 255, 130));
        } else if (currentAttackType == AttackType::DOWN_SLASH) {
            debugAttack.setFillColor(sf::Color(255, 180, 120, 130));
        } else {
            debugAttack.setFillColor(sf::Color(255, 255, 255, 120));
        }
        target.draw(debugAttack, states);
    }
    
    // Draw player
    target.draw(shape, states);
    
    // Draw eye (direction indicator)
    target.draw(eye, states);
    
    // Draw health bar
    target.draw(healthBarBg, states);
    target.draw(healthBar, states);
}
