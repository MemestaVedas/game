#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

// Forward declaration - defined in Player.hpp
enum class FacingDirection {
    LEFT,
    RIGHT
};

enum class ParticleType {
    DASH,
    HIT,
    JUMP,
    LAND
};

struct Particle {
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float lifetime;
    float maxLifetime;
    float alpha;
    
    Particle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel);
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
    
    void clear();

private:
    std::vector<std::unique_ptr<Particle>> particles;
    
    void addParticle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel);
};
