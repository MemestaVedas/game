#include "ParticleSystem.hpp"
#include <cmath>

Particle::Particle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel, float grav)
    : velocity(vel), lifetime(life), maxLifetime(life), alpha(255.0f), gravityMult(grav) {
    shape.setRadius(size);
    shape.setFillColor(color);
    shape.setOrigin(size, size);
    shape.setPosition(pos);
}

bool Particle::update(float deltaTime) {
    lifetime -= deltaTime;
    if (lifetime <= 0.0f) return false;
    
    shape.move(velocity * deltaTime);
    velocity.y += 200.0f * gravityMult * deltaTime;
    
    float lifeRatio = lifetime / maxLifetime;
    alpha = lifeRatio * 255.0f;
    sf::Color color = shape.getFillColor();
    color.a = static_cast<sf::Uint8>(alpha);
    shape.setFillColor(color);
    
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
    int numParticles = 10;
    for (int i = 0; i < numParticles; ++i) {
        float offsetX = (rand() % 40) - 20.0f;
        float offsetY = (rand() % 30) - 15.0f;
        sf::Vector2f particlePos(pos.x + offsetX, pos.y - 30.0f + offsetY);
        
        sf::Vector2f vel;
        if (dir == FacingDirection::RIGHT) {
            vel.x = -80.0f - (rand() % 120);
        } else {
            vel.x = 80.0f + (rand() % 120);
        }
        vel.y = (rand() % 60) - 30.0f;
        
        float size = 3.0f + (rand() % 5);
        float life = 0.3f + (rand() % 20) / 100.0f;
        
        sf::Color particleColor = color;
        particleColor.a = 200;
        
        addParticle(particlePos, particleColor, size, life, vel, 0.3f);
    }
}

void ParticleSystem::spawnHitEffect(sf::Vector2f pos, sf::Color color) {
    int numParticles = 15;
    for (int i = 0; i < numParticles; ++i) {
        float angle = (i / static_cast<float>(numParticles)) * 2.0f * 3.14159f;
        float speed = 120.0f + (rand() % 180);
        
        sf::Vector2f vel;
        vel.x = std::cos(angle) * speed;
        vel.y = std::sin(angle) * speed - 60.0f;
        
        float size = 4.0f + (rand() % 5);
        float life = 0.4f + (rand() % 30) / 100.0f;
        
        sf::Color particleColor = (i % 2 == 0) ? color : sf::Color::White;
        
        addParticle(pos, particleColor, size, life, vel);
    }
}

void ParticleSystem::spawnJumpEffect(sf::Vector2f pos, sf::Color color) {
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

void ParticleSystem::spawnParryEffect(sf::Vector2f pos) {
    // Bright white/gold flash burst
    int numParticles = 20;
    for (int i = 0; i < numParticles; ++i) {
        float angle = (i / static_cast<float>(numParticles)) * 2.0f * 3.14159f;
        float speed = 200.0f + (rand() % 250);
        
        sf::Vector2f vel;
        vel.x = std::cos(angle) * speed;
        vel.y = std::sin(angle) * speed;
        
        float size = 3.0f + (rand() % 6);
        float life = 0.3f + (rand() % 20) / 100.0f;
        
        // Alternate white and gold
        sf::Color particleColor = (i % 3 == 0) ? sf::Color(255, 215, 0) : sf::Color(255, 255, 255);
        
        addParticle(pos, particleColor, size, life, vel, 0.0f);
    }
}

void ParticleSystem::spawnSpellEffect(sf::Vector2f pos, FacingDirection dir) {
    // Blue energy trail
    int numParticles = 12;
    for (int i = 0; i < numParticles; ++i) {
        float offsetY = (rand() % 20) - 10.0f;
        float offsetX = (rand() % 20) - 10.0f;
        sf::Vector2f particlePos(pos.x + offsetX, pos.y + offsetY);
        
        sf::Vector2f vel;
        float dirMult = (dir == FacingDirection::RIGHT) ? -1.0f : 1.0f;
        vel.x = dirMult * (30.0f + (rand() % 60));
        vel.y = (rand() % 40) - 20.0f;
        
        float size = 4.0f + (rand() % 4);
        float life = 0.5f + (rand() % 30) / 100.0f;
        
        // Blue-cyan colors
        sf::Color particleColor;
        if (i % 3 == 0) particleColor = sf::Color(100, 180, 255, 200);
        else if (i % 3 == 1) particleColor = sf::Color(150, 220, 255, 200);
        else particleColor = sf::Color(200, 240, 255, 180);
        
        addParticle(particlePos, particleColor, size, life, vel, 0.0f);
    }
}

void ParticleSystem::spawnHealEffect(sf::Vector2f pos, sf::Color color) {
    // Green rising particles
    int numParticles = 5;
    for (int i = 0; i < numParticles; ++i) {
        float offsetX = (rand() % 40) - 20.0f;
        sf::Vector2f particlePos(pos.x + offsetX, pos.y - 10.0f);
        
        sf::Vector2f vel;
        vel.x = (rand() % 30) - 15.0f;
        vel.y = -60.0f - (rand() % 80);
        
        float size = 3.0f + (rand() % 3);
        float life = 0.6f + (rand() % 30) / 100.0f;
        
        // Green shades
        sf::Color particleColor;
        if (i % 2 == 0) particleColor = sf::Color(80, 255, 120, 200);
        else particleColor = sf::Color(120, 255, 160, 180);
        
        addParticle(particlePos, particleColor, size, life, vel, -0.5f); // Float upward
    }
}

void ParticleSystem::spawnWallSlideEffect(sf::Vector2f pos, int wallSide) {
    // Dust particles from wall contact
    int numParticles = 3;
    for (int i = 0; i < numParticles; ++i) {
        float offsetY = (rand() % 30) - 15.0f;
        sf::Vector2f particlePos(pos.x, pos.y - 20.0f + offsetY);
        
        sf::Vector2f vel;
        vel.x = wallSide * (20.0f + (rand() % 30));  // Away from wall
        vel.y = (rand() % 20) - 10.0f;
        
        float size = 2.0f + (rand() % 3);
        float life = 0.3f + (rand() % 15) / 100.0f;
        
        sf::Color particleColor = sf::Color(160, 160, 170, 150);
        
        addParticle(particlePos, particleColor, size, life, vel, 0.5f);
    }
}

void ParticleSystem::spawnComboFinisherEffect(sf::Vector2f pos, FacingDirection dir) {
    // Orange burst in attack direction
    int numParticles = 18;
    float baseAngle = (dir == FacingDirection::RIGHT) ? 0.0f : 3.14159f;
    
    for (int i = 0; i < numParticles; ++i) {
        float angle = baseAngle + ((rand() % 100) / 100.0f - 0.5f) * 2.0f;
        float speed = 150.0f + (rand() % 200);
        
        sf::Vector2f vel;
        vel.x = std::cos(angle) * speed;
        vel.y = std::sin(angle) * speed - 30.0f;
        
        float size = 4.0f + (rand() % 6);
        float life = 0.4f + (rand() % 25) / 100.0f;
        
        // Orange/yellow/red
        sf::Color particleColor;
        int colorChoice = i % 3;
        if (colorChoice == 0) particleColor = sf::Color(255, 150, 50, 220);
        else if (colorChoice == 1) particleColor = sf::Color(255, 200, 80, 200);
        else particleColor = sf::Color(255, 100, 50, 200);
        
        addParticle(pos, particleColor, size, life, vel, 0.3f);
    }
}

void ParticleSystem::spawnPogoEffect(sf::Vector2f pos) {
    // Radial burst downward
    int numParticles = 10;
    for (int i = 0; i < numParticles; ++i) {
        float angle = (i / static_cast<float>(numParticles)) * 2.0f * 3.14159f;
        float speed = 80.0f + (rand() % 100);
        
        sf::Vector2f vel;
        vel.x = std::cos(angle) * speed;
        vel.y = std::abs(std::sin(angle)) * speed * 0.5f; // Mostly horizontal/downward
        
        float size = 3.0f + (rand() % 4);
        float life = 0.3f + (rand() % 20) / 100.0f;
        
        sf::Color particleColor = (i % 2 == 0) ? sf::Color(200, 200, 255, 200) : sf::Color(255, 255, 255, 180);
        
        addParticle(pos, particleColor, size, life, vel, 0.5f);
    }
}

void ParticleSystem::clear() {
    particles.clear();
}

void ParticleSystem::addParticle(sf::Vector2f pos, sf::Color color, float size, float life, sf::Vector2f vel, float grav) {
    particles.push_back(std::make_unique<Particle>(pos, color, size, life, vel, grav));
}
