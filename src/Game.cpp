#include "Game.hpp"
#include <sstream>

Game::Game() 
    : window(sf::VideoMode(1200, 700), "Hollow Knight PvP Clone - PvE Mode", sf::Style::Close),
      gameView(sf::FloatRect(0, 0, 1200, 700)) {
    
    window.setFramerateLimit(60);
    window.setView(gameView);
    
    // Seed random for AI
    srand(static_cast<unsigned>(time(nullptr)));
    
    // Setup arena
    ground.setSize(sf::Vector2f(ARENA_WIDTH, 100.0f));
    ground.setFillColor(sf::Color(50, 50, 50));
    ground.setPosition(0, GROUND_Y);
    
    leftWall.setSize(sf::Vector2f(50.0f, ARENA_HEIGHT));
    leftWall.setFillColor(sf::Color(30, 30, 30));
    leftWall.setPosition(-50.0f, 0);
    
    rightWall.setSize(sf::Vector2f(50.0f, ARENA_HEIGHT));
    rightWall.setFillColor(sf::Color(30, 30, 30));
    rightWall.setPosition(ARENA_WIDTH, 0);
    
    // Try to load font (will use default if not available)
    if (!font.loadFromFile("assets/arial.ttf")) {
        // Try Windows system font
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            // Font not found - we'll draw without text
        }
    }
    
    // Setup UI text
    healthText.setFont(font);
    healthText.setCharacterSize(24);
    healthText.setFillColor(sf::Color::White);
    healthText.setPosition(10, 10);
    
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(sf::Color::White);
    gameOverText.setPosition(400, 250);
    
    restartText.setFont(font);
    restartText.setCharacterSize(24);
    restartText.setFillColor(sf::Color::White);
    restartText.setPosition(450, 350);
    restartText.setString("Press R to restart");
    
    // Create players
    resetGame();
}

Game::~Game() = default;

void Game::run() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        // Cap delta time to prevent physics issues on lag
        if (deltaTime > 0.1f) deltaTime = 0.1f;
        
        processEvents();
        
        if (!gameOver) {
            update(deltaTime);
        }
        
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::R && gameOver) {
                resetGame();
            }
            if (event.key.code == sf::Keyboard::Escape) {
                window.close();
            }
        }
    }
}

void Game::update(float deltaTime) {
    // Update players
    player->update(deltaTime);
    enemy->update(deltaTime);
    
    // Arena boundaries
    sf::FloatRect playerBounds = player->getHitbox();
    sf::FloatRect enemyBounds = enemy->getHitbox();
    
    // Keep players in arena
    if (player->getPosition().x < 50.0f) {
        player->setPosition(sf::Vector2f(50.0f, player->getPosition().y));
        player->setVelocity(sf::Vector2f(0.0f, player->getHitbox().top));  // Stop horizontal velocity
    }
    if (player->getPosition().x > ARENA_WIDTH - 50.0f) {
        player->setPosition(sf::Vector2f(ARENA_WIDTH - 50.0f, player->getPosition().y));
    }
    
    if (enemy->getPosition().x < 50.0f) {
        enemy->setPosition(sf::Vector2f(50.0f, enemy->getPosition().y));
    }
    if (enemy->getPosition().x > ARENA_WIDTH - 50.0f) {
        enemy->setPosition(sf::Vector2f(ARENA_WIDTH - 50.0f, enemy->getPosition().y));
    }
    
    // Check combat
    checkCombat();
    
    // Check win/lose
    if (player->isDead()) {
        gameOver = true;
        playerWon = false;
        gameOverText.setString("You Died!");
        gameOverText.setFillColor(sf::Color::Red);
    } else if (enemy->isDead()) {
        gameOver = true;
        playerWon = true;
        gameOverText.setString("Victory!");
        gameOverText.setFillColor(sf::Color::Green);
    }
}

void Game::checkCombat() {
    // Player attacking enemy
    if (player->isAttacking()) {
        sf::FloatRect attackBox = player->getAttackHitbox();
        sf::FloatRect enemyBox = enemy->getHitbox();
        
        if (attackBox.intersects(enemyBox) && !enemy->isInvulnerable()) {
            enemy->takeDamage(10);
        }
    }
    
    // Enemy attacking player
    if (enemy->isAttacking()) {
        sf::FloatRect attackBox = enemy->getAttackHitbox();
        sf::FloatRect playerBox = player->getHitbox();
        
        if (attackBox.intersects(playerBox) && !player->isInvulnerable()) {
            player->takeDamage(10);
        }
    }
}

void Game::resetGame() {
    // Create player on left side
    player = std::make_unique<HumanPlayer>(sf::Color(100, 150, 255), sf::Vector2f(300.0f, GROUND_Y));
    
    // Create enemy on right side
    enemy = std::make_unique<AIPlayer>(sf::Color(255, 80, 80), sf::Vector2f(900.0f, GROUND_Y), player.get());
    
    gameOver = false;
    playerWon = false;
}

void Game::render() {
    window.clear(sf::Color(20, 20, 30));
    
    // Draw arena
    window.draw(ground);
    window.draw(leftWall);
    window.draw(rightWall);
    
    // Draw players
    window.draw(*player);
    window.draw(*enemy);
    
    // Draw UI
    drawUI();
    
    window.display();
}

void Game::drawUI() {
    // Health bars
    float barWidth = 200.0f;
    float barHeight = 20.0f;
    
    // Player health bar (top left)
    sf::RectangleShape playerHealthBg(sf::Vector2f(barWidth, barHeight));
    playerHealthBg.setFillColor(sf::Color(50, 50, 50));
    playerHealthBg.setPosition(10, 10);
    window.draw(playerHealthBg);
    
    sf::RectangleShape playerHealthBar(sf::Vector2f(barWidth * (player->getHealth() / 100.0f), barHeight));
    playerHealthBar.setFillColor(sf::Color(100, 200, 100));
    playerHealthBar.setPosition(10, 10);
    window.draw(playerHealthBar);
    
    // Enemy health bar (top right)
    sf::RectangleShape enemyHealthBg(sf::Vector2f(barWidth, barHeight));
    enemyHealthBg.setFillColor(sf::Color(50, 50, 50));
    enemyHealthBg.setPosition(ARENA_WIDTH - barWidth - 10, 10);
    window.draw(enemyHealthBg);
    
    sf::RectangleShape enemyHealthBar(sf::Vector2f(barWidth * (enemy->getHealth() / 100.0f), barHeight));
    enemyHealthBar.setFillColor(sf::Color(200, 100, 100));
    enemyHealthBar.setPosition(ARENA_WIDTH - barWidth - 10, 10);
    window.draw(enemyHealthBar);
    
    // Controls hint
    sf::Text controlsText;
    controlsText.setFont(font);
    controlsText.setCharacterSize(16);
    controlsText.setFillColor(sf::Color(150, 150, 150));
    controlsText.setString("A/D: Move | Space: Jump | Shift: Dash | LMB: Attack | ESC: Quit");
    controlsText.setPosition(10, ARENA_HEIGHT - 30);
    window.draw(controlsText);
    
    // Game over screen
    if (gameOver) {
        // Dark overlay
        sf::RectangleShape overlay(sf::Vector2f(ARENA_WIDTH, ARENA_HEIGHT));
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(overlay);
        
        window.draw(gameOverText);
        window.draw(restartText);
    }
}
