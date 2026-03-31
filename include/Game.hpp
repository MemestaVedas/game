#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include <vector>
#include <cmath>
#include "Player.hpp"
#include "HumanPlayer.hpp"
#include "AIPlayer.hpp"
#include "ParticleSystem.hpp"

struct Projectile {
    sf::RectangleShape shape;
    sf::CircleShape glow;
    sf::Vector2f velocity;
    float lifetime;
    int damage;
    int ownerID;
    bool alive = true;
    
    void update(float dt) {
        lifetime -= dt;
        if (lifetime <= 0) alive = false;
        shape.move(velocity * dt);
        glow.move(velocity * dt);
        float alpha = 100.0f + 50.0f * std::sin(lifetime * 15.0f);
        sf::Color c = glow.getFillColor();
        c.a = static_cast<sf::Uint8>(std::max(0.0f, std::min(255.0f, alpha)));
        glow.setFillColor(c);
    }
};

struct Platform {
    sf::RectangleShape shape;
    sf::RectangleShape topEdge;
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
    
    sf::RenderWindow window;
    sf::View gameView;
    
    std::unique_ptr<HumanPlayer> player;
    std::unique_ptr<AIPlayer> enemy;
    
    bool gameOver = false;
    bool playerWon = false;
    bool showHitboxDebug = false;
    
    sf::Font font;
    sf::Text healthText;
    sf::Text gameOverText;
    sf::Text restartText;
    sf::Text comboText;
    
    ParticleSystem particleSystem;
    
    sf::RectangleShape ground;
    sf::RectangleShape groundDetail;
    sf::RectangleShape leftWall;
    sf::RectangleShape rightWall;
    sf::RectangleShape skyGradientTop;
    sf::RectangleShape skyGradientBottom;
    std::vector<sf::CircleShape> backgroundStars;
    float ambienceTimer = 0.0f;
    
    std::vector<Platform> platforms;
    std::vector<sf::FloatRect> platformRects;
    std::vector<Projectile> projectiles;
    
    float screenShakeTimer = 0.0f;
    float screenShakeIntensity = 0.0f;
    float hitstopTimer = 0.0f;
    sf::Vector2f originalViewCenter;
    
    static constexpr float ARENA_WIDTH = 1200.0f;
    static constexpr float ARENA_HEIGHT = 700.0f;
    static constexpr float GROUND_Y = 550.0f;
};
