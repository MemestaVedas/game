#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

enum class FacingDirection {
    LEFT,
    RIGHT
};

struct Particle {
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float lifetime;
    float maxLifetime;
    float alpha;
    float gravityMult;
    
    Particle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel, float grav = 1.0f);
    bool update(float deltaTime);
    void draw(sf::RenderTarget& target) const;
};

class ParticleSystem {
public:
    ParticleSystem();
    
    void update(float deltaTime);
    void draw(sf::RenderTarget& target) const;
    
    // Effect spawners
    void spawnDashEffect(sf::Vector2f pos, FacingDirection dir, sf::Color color);
    void spawnHitEffect(sf::Vector2f pos, sf::Color color);
    void spawnJumpEffect(sf::Vector2f pos, sf::Color color);
    void spawnLandEffect(sf::Vector2f pos, sf::Color color);
    void spawnParryEffect(sf::Vector2f pos);
    void spawnSpellEffect(sf::Vector2f pos, FacingDirection dir);
    void spawnHealEffect(sf::Vector2f pos, sf::Color color);
    void spawnWallSlideEffect(sf::Vector2f pos, int wallSide);
    void spawnComboFinisherEffect(sf::Vector2f pos, FacingDirection dir);
    void spawnPogoEffect(sf::Vector2f pos);
    
    void clear();

private:
    std::vector<std::unique_ptr<Particle>> particles;
    
    void addParticle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel, float grav = 1.0f);
};
