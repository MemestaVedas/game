#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "ParticleSystem.hpp"

enum class PlayerState {
    IDLE,
    RUNNING,
    JUMPING,
    DASHING,
    ATTACKING,
    HITSTUN
};

enum class FacingDirection {
    LEFT,
    RIGHT
};

class Player : public sf::Drawable {
public:
    Player(sf::Color color, sf::Vector2f startPos);
    virtual ~Player() = default;

    // Update called every frame
    virtual void update(float deltaTime);
    
    // Input handling (overridden by Human/AI)
    virtual void handleInput() = 0;

    // Actions
    void moveLeft();
    void moveRight();
    void jump();
    void dash();
    void attack();
    
    // Combat
    void takeDamage(int damage);
    bool isDead() const { return health <= 0; }
    int getHealth() const { return health; }
    
    // Getters
    sf::FloatRect getHitbox() const { return shape.getGlobalBounds(); }
    sf::FloatRect getAttackHitbox() const;
    sf::Vector2f getPosition() const { return shape.getPosition(); }
    FacingDirection getFacing() const { return facing; }
    PlayerState getState() const { return state; }
    bool isAttacking() const { return state == PlayerState::ATTACKING; }
    bool isInvulnerable() const { return invulnerableTimer > 0 || state == PlayerState::DASHING; }

    // For collision resolution
    void setPosition(sf::Vector2f pos) { shape.setPosition(pos); }
    void setVelocity(sf::Vector2f vel) { velocity = vel; }

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void updatePhysics(float deltaTime);
    void updateTimers(float deltaTime);
    
    // Visual representation
    sf::RectangleShape shape;
    sf::RectangleShape attackVisual;
    sf::CircleShape eye;  // Direction indicator
    sf::RectangleShape healthBar;
    sf::RectangleShape healthBarBg;
    
    // Physics
    sf::Vector2f velocity;
    float speed = 200.0f;
    float jumpForce = 400.0f;
    float gravity = 1000.0f;
    float dashSpeed = 600.0f;
    
    // State
    PlayerState state = PlayerState::IDLE;
    FacingDirection facing = FacingDirection::RIGHT;
    bool isGrounded = false;
    
    // Combat
    int maxHealth = 100;
    int health = 100;
    int attackDamage = 10;
    
    // Timers (in seconds)
    float attackTimer = 0.0f;
    float attackDuration = 0.3f;
    float dashTimer = 0.0f;
    float dashDuration = 0.2f;
    float dashCooldown = 0.0f;
    float dashCooldownDuration = 1.0f;
    float invulnerableTimer = 0.0f;
    float hitstunTimer = 0.0f;
    float hitstunDuration = 0.3f;
    
    // Ground level (for simple platform)
    float groundY = 500.0f;
    
    // Visual effects
    bool wasGrounded = true;
    bool wasDashing = false;
    
public:
    // Particle system reference (set by Game)
    ParticleSystem* particles = nullptr;
};
