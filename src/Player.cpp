#include "Player.hpp"
#include <cmath>

Player::Player(sf::Color color, sf::Vector2f startPos) {
    // Setup visual representation (simple rectangle for now)
    shape.setSize(sf::Vector2f(40.0f, 60.0f));
    shape.setFillColor(color);
    shape.setOrigin(20.0f, 60.0f);  // Origin at bottom center
    shape.setPosition(startPos);
    
    // Setup attack visual (hidden by default)
    attackVisual.setSize(sf::Vector2f(60.0f, 30.0f));
    attackVisual.setFillColor(sf::Color(255, 255, 255, 150));
    attackVisual.setOrigin(0.0f, 15.0f);
    attackVisual.setPosition(startPos);
}

void Player::update(float deltaTime) {
    handleInput();
    updateTimers(deltaTime);
    updatePhysics(deltaTime);
}

void Player::updateTimers(float deltaTime) {
    // Attack timer
    if (attackTimer > 0.0f) {
        attackTimer -= deltaTime;
        if (attackTimer <= 0.0f) {
            state = PlayerState::IDLE;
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
}

void Player::updatePhysics(float deltaTime) {
    // Apply gravity
    if (!isGrounded) {
        velocity.y += gravity * deltaTime;
    }
    
    // Apply velocity
    shape.move(velocity * deltaTime);
    
    // Ground collision
    sf::Vector2f pos = shape.getPosition();
    if (pos.y >= groundY) {
        pos.y = groundY;
        shape.setPosition(pos);
        velocity.y = 0.0f;
        isGrounded = true;
        
        if (state == PlayerState::JUMPING) {
            state = PlayerState::IDLE;
        }
    } else {
        isGrounded = false;
    }
    
    // Update attack visual position
    attackVisual.setPosition(pos);
    if (facing == FacingDirection::RIGHT) {
        attackVisual.setPosition(pos.x + 20.0f, pos.y - 30.0f);
    } else {
        attackVisual.setPosition(pos.x - 80.0f, pos.y - 30.0f);
    }
}

void Player::moveLeft() {
    if (state == PlayerState::ATTACKING || state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;
    
    facing = FacingDirection::LEFT;
    velocity.x = -speed;
    if (isGrounded && state != PlayerState::JUMPING) {
        state = PlayerState::RUNNING;
    }
}

void Player::moveRight() {
    if (state == PlayerState::ATTACKING || state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;
    
    facing = FacingDirection::RIGHT;
    velocity.x = speed;
    if (isGrounded && state != PlayerState::JUMPING) {
        state = PlayerState::RUNNING;
    }
}

void Player::jump() {
    if (state == PlayerState::ATTACKING || state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;
    
    if (isGrounded) {
        velocity.y = -jumpForce;
        isGrounded = false;
        state = PlayerState::JUMPING;
    }
}

void Player::dash() {
    if (state == PlayerState::ATTACKING || state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;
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
}

void Player::attack() {
    if (state == PlayerState::ATTACKING || state == PlayerState::DASHING || state == PlayerState::HITSTUN) return;
    
    state = PlayerState::ATTACKING;
    attackTimer = attackDuration;
    velocity.x = 0.0f;  // Stop moving while attacking
}

void Player::takeDamage(int damage) {
    if (isInvulnerable()) return;
    
    health -= damage;
    if (health < 0) health = 0;
    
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
    if (state != PlayerState::ATTACKING) {
        return sf::FloatRect(0, 0, 0, 0);  // No hitbox when not attacking
    }
    return attackVisual.getGlobalBounds();
}

void Player::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    // Draw attack visual if attacking
    if (state == PlayerState::ATTACKING) {
        target.draw(attackVisual, states);
    }
    
    // Draw player
    target.draw(shape, states);
}
