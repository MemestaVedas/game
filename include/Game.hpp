#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include <vector>
#include "Player.hpp"
#include "HumanPlayer.hpp"
#include "AIPlayer.hpp"
#include "ParticleSystem.hpp"

// Projectile for spell attacks
struct Projectile {
    sf::RectangleShape shape;
    sf::CircleShape glow;
    sf::Vector2f velocity;
    float lifetime;
    int damage;
    int ownerID;  // 0 = player, 1 = enemy
    bool alive = true;
    
    void update(float dt) {
        lifetime -= dt;
        if (lifetime <= 0) alive = false;
        shape.move(velocity * dt);
        glow.move(velocity * dt);
        // Pulse glow
        float alpha = 100.0f + 50.0f * std::sin(lifetime * 15.0f);
        sf::Color c = glow.getFillColor();
        c.a = static_cast<sf::Uint8>(std::max(0.0f, std::min(255.0f, alpha)));
        glow.setFillColor(c);
    }
};

// Platform structure
struct Platform {
    sf::RectangleShape shape;
    sf::RectangleShape topEdge;  // Visual highlight on top
    sf::FloatRect bounds;
};

class Game {
public:
    Game();
    ~Game();
    
    void run();

private:
    void processEvents();
    void update(float deltaTime);
    void render();
    void checkCombat();
    void resetGame();
    void drawUI();
    void toggleFullscreen();
    void createWindow();
    void updateProjectiles(float deltaTime);
    void spawnProjectile(Player* caster, int ownerID);
    void setupPlatforms();
    void generateSounds();
    void applyLetterboxView();
    
    // Window
    sf::RenderWindow window;
    sf::View gameView;
    sf::View uiView;  // For HUD elements that don't move with camera
    bool isFullscreen = false;
    
    // Players
    std::unique_ptr<HumanPlayer> player;
    std::unique_ptr<AIPlayer> enemy;
    
    // Game state
    bool gameOver = false;
    bool playerWon = false;
    
    // UI
    sf::Font font;
    sf::Text gameOverText;
    sf::Text restartText;
    sf::Text comboText;
    
    // Particle system
    ParticleSystem particleSystem;
    
    // Arena
    sf::RectangleShape ground;
    sf::RectangleShape groundDetail;
    sf::RectangleShape leftWall;
    sf::RectangleShape rightWall;
    sf::RectangleShape ceiling;
    
    // Platforms
    std::vector<Platform> platforms;
    std::vector<sf::FloatRect> platformRects;
    
    // Projectiles
    std::vector<Projectile> projectiles;
    
    // Screen shake
    float screenShakeTimer = 0.0f;
    float screenShakeIntensity = 0.0f;
    sf::Vector2f originalViewCenter;
    
    // Hitstop
    float hitstopTimer = 0.0f;
    
    // Screen flash (for parry)
    float screenFlashTimer = 0.0f;
    
    // Sound effects
    sf::SoundBuffer hitBuffer;
    sf::SoundBuffer dashBuffer;
    sf::SoundBuffer jumpBuffer;
    sf::SoundBuffer parryBuffer;
    sf::SoundBuffer spellBuffer;
    sf::SoundBuffer healBuffer;
    sf::SoundBuffer deathBuffer;
    sf::SoundBuffer comboBuffer;
    sf::SoundBuffer landBuffer;
    sf::Sound hitSound;
    sf::Sound dashSound;
    sf::Sound jumpSound;
    sf::Sound parrySound;
    sf::Sound spellSound;
    sf::Sound healSound;
    sf::Sound deathSound;
    sf::Sound comboSound;
    sf::Sound landSound;
    
    // Constants
    static constexpr float ARENA_WIDTH = 1200.0f;
    static constexpr float ARENA_HEIGHT = 700.0f;
    static constexpr float GROUND_Y = 550.0f;
    static constexpr float VIEW_WIDTH = 1200.0f;
    static constexpr float VIEW_HEIGHT = 700.0f;
    static constexpr float WALL_THICKNESS = 20.0f;
};
