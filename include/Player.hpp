#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "Common.hpp"
#include "ParticleSystem.hpp"

class Player : public sf::Drawable {
public:
    Player(sf::Color color, sf::Vector2f startPos);
    virtual ~Player() = default;

    virtual void update(float deltaTime);
    virtual void handleInput() = 0;

    // Actions
    void moveLeft();
    void moveRight();
    void jump();
    void dash();
    void attack();
    void attackUp();
    void attackDown();
    void block();
    void castSpell();
    void startHeal();
    void stopHeal();
    void wallJump();
    
    // Combat
    void takeDamage(int damage);
    bool isDead() const { return health <= 0; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    
    // Soul system
    float getSoul() const { return soul; }
    float getMaxSoul() const { return maxSoul; }
    void addSoul(float amount);
    
    // Getters
    sf::FloatRect getHitbox() const {
        sf::FloatRect body = shape.getGlobalBounds();
        body.left += 6.0f;
        body.top += 4.0f;
        body.width -= 12.0f;
        body.height -= 8.0f;

        if (state == PlayerState::DASHING) {
            body.left += 2.0f;
            body.top += 6.0f;
            body.width -= 4.0f;
            body.height -= 12.0f;
        } else if (!isGrounded) {
            body.left += 1.0f;
            body.top += 3.0f;
            body.width -= 2.0f;
            body.height -= 6.0f;
        }

        return body;
    }
    sf::FloatRect getAttackHitbox() const;
    sf::Vector2f getPosition() const { return shape.getPosition(); }
    sf::Vector2f getVelocity() const { return velocity; }
    FacingDirection getFacing() const { return facing; }
    PlayerState getState() const { return state; }
    AttackType getAttackType() const { return currentAttackType; }
    int getAttackDamage() const { return attackDamage; }
    int getComboCount() const { return comboCount; }
    int getJumpsRemaining() const { return jumpsRemaining; }
    bool isAttacking() const { return state == PlayerState::ATTACKING; }
    bool isInvulnerable() const { return invulnerableTimer > 0 || state == PlayerState::DASHING; }
    bool isParrying() const { return state == PlayerState::BLOCKING && parryActive; }
    bool isBlocking() const { return state == PlayerState::BLOCKING && !parryActive; }
    bool getIsGrounded() const { return isGrounded; }
    bool getIsWallSliding() const { return isWallSliding; }
    int getWallSide() const;  // -1 left, 0 none, +1 right
    bool isCasting() const { return state == PlayerState::CASTING; }
    bool isHealing() const { return state == PlayerState::HEALING; }

    // Setters
    void setPosition(sf::Vector2f pos) { shape.setPosition(pos); }
    void setVelocity(sf::Vector2f vel) { velocity = vel; }
    void setTouchingLeftWall(bool v) { isTouchingLeftWall = v; }
    void setTouchingRightWall(bool v) { isTouchingRightWall = v; }
    void setJumpHeld(bool held) { jumpHeld = held; }
    void setPlatforms(std::vector<sf::FloatRect>* p) { platformRects = p; }
    void setAttackInputDirection(int yDir) { attackInputY = yDir; }
    bool consumeAttackLanded();
    bool isAttackHitboxActive() const;
    
    // Hitstop support
    void applyPogoBounce();
    void applyParryStun();

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void updatePhysics(float deltaTime);
    void updateTimers(float deltaTime);
    void beginAttack(AttackType type);
    bool canCancelAttack() const;
    
    // Visual representation
    sf::RectangleShape shape;
    sf::RectangleShape attackVisual;
    sf::RectangleShape upAttackVisual;
    sf::RectangleShape downAttackVisual;
    sf::CircleShape eye;
    sf::RectangleShape healthBar;
    sf::RectangleShape healthBarBg;
    sf::RectangleShape soulBar;
    sf::RectangleShape soulBarBg;
    
    // Physics
    sf::Vector2f velocity;
    float speed = 250.0f;
    float groundAcceleration = 2400.0f;
    float groundDeceleration = 2100.0f;
    float airAcceleration = 1300.0f;
    float airDeceleration = 900.0f;
    float jumpForce = 420.0f;
    float gravity = 1000.0f;
    float dashSpeed = 600.0f;
    float wallSlideGravity = 200.0f;
    float desiredMoveX = 0.0f;
    float coyoteTimer = 0.0f;
    float coyoteTime = 0.08f;
    float jumpBufferTimer = 0.0f;
    float jumpBufferTime = 0.1f;
    
    // State
    PlayerState state = PlayerState::IDLE;
    FacingDirection facing = FacingDirection::RIGHT;
    bool isGrounded = false;
    
    // Wall mechanics
    bool isTouchingLeftWall = false;
    bool isTouchingRightWall = false;
    bool isWallSliding = false;
    bool jumpHeld = false;
    float wallJumpLockTimer = 0.0f;
    float wallJumpLockDuration = 0.12f;
    float wallSlideParticleTimer = 0.0f;
    
    // Double jump
    int jumpsRemaining = 2;
    int maxJumps = 2;
    
    // Combat
    int maxHealth = 100;
    int health = 100;
    int attackDamage = 10;
    AttackType currentAttackType = AttackType::NONE;
    int attackInputY = 0;
    bool attackHitLanded = false;
    
    // Combo system
    int comboCount = 0;
    float comboTimer = 0.0f;
    float comboWindow = 0.5f;
    bool canCombo = false;
    
    // Soul system
    float soul = 0.0f;
    float maxSoul = 100.0f;
    
    // Heal
    float healTimer = 0.0f;
    float healTickRate = 0.1f;
    float healTickTimer = 0.0f;
    float totalHealed = 0.0f;
    float maxHealAmount = 30.0f;
    
    // Parry / Block
    float blockTimer = 0.0f;
    float parryWindow = 0.15f;
    float blockDuration = 0.5f;
    bool parryActive = false;
    float blockCooldown = 0.0f;
    float blockCooldownDuration = 0.8f;
    
    // Timers
    float attackTimer = 0.0f;
    float attackDuration = 0.3f;
    float attackStartupDuration = 0.07f;
    float attackActiveDuration = 0.09f;
    float attackRecoveryDuration = 0.12f;
    float attackElapsed = 0.0f;
    bool attackQueued = false;
    AttackType queuedAttackType = AttackType::NONE;
    float dashTimer = 0.0f;
    float dashDuration = 0.2f;
    float dashCooldown = 0.0f;
    float dashCooldownDuration = 0.8f;
    float invulnerableTimer = 0.0f;
    float hitstunTimer = 0.0f;
    float hitstunDuration = 0.3f;
    float castTimer = 0.0f;
    float castDuration = 0.35f;
    
    // Ground level
    float groundY = 500.0f;
    
    // Visual effects
    bool wasGrounded = true;
    
    // Platform support
    std::vector<sf::FloatRect>* platformRects = nullptr;
    bool onPlatform = false;
    float currentPlatformY = 0.0f;
    
public:
    ParticleSystem* particles = nullptr;
};
