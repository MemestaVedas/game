#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "Player.hpp"
#include "HumanPlayer.hpp"
#include "AIPlayer.hpp"
#include "ParticleSystem.hpp"

// Forward declaration - NetworkManager disabled for now (requires Boost)
// #include "NetworkManager.hpp"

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
    
    // Window
    sf::RenderWindow window;
    sf::View gameView;
    
    // Players
    std::unique_ptr<HumanPlayer> player;
    std::unique_ptr<AIPlayer> enemy;
    
    // Game state
    bool gameOver = false;
    bool playerWon = false;
    
    // UI
    sf::Font font;
    sf::Text healthText;
    sf::Text gameOverText;
    sf::Text restartText;
    
    // Particle system
    ParticleSystem particleSystem;
    
    // Arena
    sf::RectangleShape ground;
    sf::RectangleShape groundDetail;
    sf::RectangleShape leftWall;
    sf::RectangleShape rightWall;
    
    // Screen shake
    float screenShakeTimer = 0.0f;
    float screenShakeIntensity = 0.0f;
    sf::Vector2f originalViewCenter;
    
    // Constants
    const float ARENA_WIDTH = 1200.0f;
    const float ARENA_HEIGHT = 600.0f;
    const float GROUND_Y = 500.0f;
};
