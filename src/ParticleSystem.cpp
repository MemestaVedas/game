#include "ParticleSystem.hpp"
#include <cmath>

Particle::Particle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel)
    : velocity(vel), lifetime(life), maxLifetime(life), alpha(255.0f) {
    shape.setRadius(size);
    shape.setFillColor(color);
    shape.setOrigin(size, size);
    shape.setPosition(pos);
}

bool Particle::update(float deltaTime) {
    lifetime -= deltaTime;
    if (lifetime <= 0.0f) return false;
    
    // Move particle
    shape.move(velocity * deltaTime);
    
    // Apply gravity
    velocity.y += 200.0f * deltaTime;
    
    // Fade out
    float lifeRatio = lifetime / maxLifetime;
    alpha = lifeRatio * 255.0f;
    sf::Color color = shape.getFillColor();
    color.a = static_cast<sf::Uint8>(alpha);
    shape.setFillColor(color);
    
    // Shrink
    float scale = 0.5f + (lifeRatio * 0.5f);
    shape.setScale(scale, scale);
    
    return true;
}

void Particle::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

ParticleSystem::ParticleSystem() {}

void ParticleSystem::update(float deltaTime) {
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [deltaTime](std::unique_ptr<Particle>& p) { return !p->update(deltaTime); }
        ),
        particles.end()
    );
}

void ParticleSystem::draw(sf::RenderTarget& target) const {
    for (const auto& particle : particles) {
        particle->draw(target);
    }
}

void ParticleSystem::spawnDashEffect(sf::Vector2f pos, FacingDirection dir, sf::Color color) {
    // Spawn trail particles behind the dash
    int numParticles = 8;
    for (int i = 0; i < numParticles; ++i) {
        float offsetX = (rand() % 40) - 20.0f;
        float offsetY = (rand() % 30) - 15.0f;
        sf::Vector2f particlePos(pos.x + offsetX, pos.y - 30.0f + offsetY);
        
        sf::Vector2f vel;
        if (dir == FacingDirection::RIGHT) {
            vel.x = -50.0f - (rand() % 100);
        } else {
            vel.x = 50.0f + (rand() % 100);
        }
        vel.y = (rand() % 60) - 30.0f;
        
        float size = 3.0f + (rand() % 4);
        float life = 0.3f + (rand() % 20) / 100.0f;
        
        sf::Color particleColor = color;
        particleColor.a = 200;
        
        addParticle(particlePos, particleColor, size, life, vel);
    }
}

void ParticleSystem::spawnHitEffect(sf::Vector2f pos, sf::Color color) {
    // Spawn burst particles
    int numParticles = 12;
    for (int i = 0; i < numParticles; ++i) {
        float angle = (i / static_cast<float>(numParticles)) * 2.0f * 3.14159f;
        float speed = 100.0f + (rand() % 150);
        
        sf::Vector2f vel;
        vel.x = std::cos(angle) * speed;
        vel.y = std::sin(angle) * speed - 50.0f;
        
        float size = 4.0f + (rand() % 5);
        float life = 0.4f + (rand() % 30) / 100.0f;
        
        // Alternate between white and the hit color
        sf::Color particleColor = (i % 2 == 0) ? color : sf::Color::White;
        
        addParticle(pos, particleColor, size, life, vel);
    }
}

void ParticleSystem::spawnJumpEffect(sf::Vector2f pos, sf::Color color) {
    // Spawn dust particles at feet
    int numParticles = 6;
    for (int i = 0; i < numParticles; ++i) {
        float offsetX = (rand() % 40) - 20.0f;
        sf::Vector2f particlePos(pos.x + offsetX, pos.y);
        
        sf::Vector2f vel;
        vel.x = (rand() % 100) - 50.0f;
        vel.y = -30.0f - (rand() % 50);
        
        float size = 2.0f + (rand() % 3);
        float life = 0.3f + (rand() % 20) / 100.0f;
        
        sf::Color particleColor = sf::Color(200, 200, 200, 150);
        
        addParticle(particlePos, particleColor, size, life, vel);
    }
}

void ParticleSystem::spawnLandEffect(sf::Vector2f pos, sf::Color color) {
    // Spawn dust particles when landing
    int numParticles = 8;
    for (int i = 0; i < numParticles; ++i) {
        float offsetX = (rand() % 50) - 25.0f;
        sf::Vector2f particlePos(pos.x + offsetX, pos.y);
        
        sf::Vector2f vel;
        vel.x = (rand() % 150) - 75.0f;
        vel.y = -20.0f - (rand() % 40);
        
        float size = 3.0f + (rand() % 4);
        float life = 0.4f + (rand() % 30) / 100.0f;
        
        sf::Color particleColor = sf::Color(180, 180, 180, 180);
        
        addParticle(particlePos, particleColor, size, life, vel);
    }
}

void ParticleSystem::clear() {
    particles.clear();
}

void ParticleSystem::addParticle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel) {
    particles.push_back(std::make_unique<Particle>(pos, color, size, life, vel));
}
