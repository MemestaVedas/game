#include "Game.hpp"
#include <sstream>

Game::Game() 
    : window(sf::VideoMode(1200, 700), "Hollow Knight PvP Clone - PvE Mode", sf::Style::Close),
      gameView(sf::FloatRect(0, 0, 1200, 700)) {
    
    window.setFramerateLimit(60);
    window.setView(gameView);
    
    // Seed random for AI
    srand(static_cast<unsigned>(time(nullptr)));
    
    // Setup arena with gradient effect
    ground.setSize(sf::Vector2f(ARENA_WIDTH, 100.0f));
    ground.setFillColor(sf::Color(40, 40, 50));
    ground.setPosition(0, GROUND_Y);
    
    // Ground detail (lighter strip at top)
    groundDetail.setSize(sf::Vector2f(ARENA_WIDTH, 5.0f));
    groundDetail.setFillColor(sf::Color(80, 80, 90));
    groundDetail.setPosition(0, GROUND_Y);
    
    leftWall.setSize(sf::Vector2f(50.0f, ARENA_HEIGHT));
    leftWall.setFillColor(sf::Color(25, 25, 30));
    leftWall.setPosition(-50.0f, 0);
    
    rightWall.setSize(sf::Vector2f(50.0f, ARENA_HEIGHT));
    rightWall.setFillColor(sf::Color(25, 25, 30));
    rightWall.setPosition(ARENA_WIDTH, 0);

    skyGradientTop.setSize(sf::Vector2f(ARENA_WIDTH, ARENA_HEIGHT * 0.6f));
    skyGradientTop.setFillColor(sf::Color(16, 20, 34));
    skyGradientTop.setPosition(0.0f, 0.0f);

    skyGradientBottom.setSize(sf::Vector2f(ARENA_WIDTH, ARENA_HEIGHT * 0.45f));
    skyGradientBottom.setFillColor(sf::Color(20, 24, 40, 220));
    skyGradientBottom.setPosition(0.0f, ARENA_HEIGHT * 0.35f);

    for (int i = 0; i < 90; ++i) {
        sf::CircleShape star;
        float radius = 1.0f + static_cast<float>(rand() % 3);
        star.setRadius(radius);
        star.setFillColor(sf::Color(180, 190, 230, static_cast<sf::Uint8>(60 + (rand() % 130))));
        star.setPosition(static_cast<float>(rand() % static_cast<int>(ARENA_WIDTH)),
                         static_cast<float>(rand() % static_cast<int>(ARENA_HEIGHT - 120)));
        backgroundStars.push_back(star);
    }
    
    // Store original view center for screen shake
    originalViewCenter = gameView.getCenter();
    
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

    comboText.setFont(font);
    comboText.setCharacterSize(20);
    comboText.setFillColor(sf::Color(220, 220, 255));
    comboText.setPosition(10, 64);
    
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
            if (event.key.code == sf::Keyboard::F3) {
                showHitboxDebug = !showHitboxDebug;
            }
            if (event.key.code == sf::Keyboard::Escape) {
                window.close();
            }
        }
    }
}

void Game::update(float deltaTime) {
    if (hitstopTimer > 0.0f) {
        hitstopTimer -= deltaTime;
        if (hitstopTimer < 0.0f) {
            hitstopTimer = 0.0f;
        }
        return;
    }

    ambienceTimer += deltaTime;

    for (size_t i = 0; i < backgroundStars.size(); ++i) {
        sf::Color c = backgroundStars[i].getFillColor();
        float phase = ambienceTimer * 1.3f + static_cast<float>(i) * 0.21f;
        float alpha = 55.0f + 90.0f * (0.5f + 0.5f * std::sin(phase));
        c.a = static_cast<sf::Uint8>(std::max(35.0f, std::min(170.0f, alpha)));
        backgroundStars[i].setFillColor(c);
    }

    // Update particles
    particleSystem.update(deltaTime);
    
    // Update screen shake
    if (screenShakeTimer > 0.0f) {
        screenShakeTimer -= deltaTime;
        float shakeX = ((rand() % 100) - 50) / 50.0f * screenShakeIntensity;
        float shakeY = ((rand() % 100) - 50) / 50.0f * screenShakeIntensity;
        gameView.setCenter(originalViewCenter + sf::Vector2f(shakeX, shakeY));
        window.setView(gameView);
        
        if (screenShakeTimer <= 0.0f) {
            gameView.setCenter(originalViewCenter);
            window.setView(gameView);
        }
    }
    
    // Update wall contact state before physics.
    player->setTouchingLeftWall(player->getPosition().x <= 55.0f);
    player->setTouchingRightWall(player->getPosition().x >= ARENA_WIDTH - 55.0f);
    enemy->setTouchingLeftWall(enemy->getPosition().x <= 55.0f);
    enemy->setTouchingRightWall(enemy->getPosition().x >= ARENA_WIDTH - 55.0f);

    // Update players
    player->update(deltaTime);
    enemy->update(deltaTime);
    
    // Arena boundaries
    sf::FloatRect playerBounds = player->getHitbox();
    sf::FloatRect enemyBounds = enemy->getHitbox();
    
    // Keep players in arena
    if (player->getPosition().x < 50.0f) {
        player->setPosition(sf::Vector2f(50.0f, player->getPosition().y));
        player->setVelocity(sf::Vector2f(0.0f, player->getVelocity().y));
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
    auto hasMeaningfulOverlap = [](const sf::FloatRect& a, const sf::FloatRect& b) {
        sf::FloatRect overlap;
        if (!a.intersects(b, overlap)) {
            return false;
        }
        return (overlap.width * overlap.height) >= 30.0f;
    };

    // Player attacking enemy
    if (player->isAttacking()) {
        sf::FloatRect attackBox = player->getAttackHitbox();
        sf::FloatRect enemyBox = enemy->getHitbox();
        
        if (hasMeaningfulOverlap(attackBox, enemyBox) && !enemy->isInvulnerable()) {
            if (!player->consumeAttackLanded()) {
                static_cast<Player*>(enemy.get())->takeDamage(player->getAttackDamage());
                hitstopTimer = 0.045f;
            }
            // Screen shake on hit
            screenShakeTimer = 0.15f;
            screenShakeIntensity = 5.0f;
        }
    }
    
    // Enemy attacking player
    if (enemy->isAttacking()) {
        sf::FloatRect attackBox = enemy->getAttackHitbox();
        sf::FloatRect playerBox = player->getHitbox();
        
        if (hasMeaningfulOverlap(attackBox, playerBox) && !player->isInvulnerable()) {
            if (!enemy->consumeAttackLanded()) {
                static_cast<Player*>(player.get())->takeDamage(enemy->getAttackDamage());
                hitstopTimer = 0.045f;
            }
            // Screen shake on hit
            screenShakeTimer = 0.15f;
            screenShakeIntensity = 5.0f;
        }
    }
}

void Game::resetGame() {
    // Create player on left side
    player = std::make_unique<HumanPlayer>(sf::Color(100, 150, 255), sf::Vector2f(300.0f, GROUND_Y));
    player->particles = &particleSystem;
    
    // Create enemy on right side
    enemy = std::make_unique<AIPlayer>(sf::Color(255, 80, 80), sf::Vector2f(900.0f, GROUND_Y), player.get());
    enemy->particles = &particleSystem;
    
    // Clear particles
    particleSystem.clear();
    
    // Reset screen shake
    screenShakeTimer = 0.0f;
    gameView.setCenter(originalViewCenter);
    window.setView(gameView);
    
    gameOver = false;
    playerWon = false;
}

void Game::render() {
    window.clear(sf::Color(10, 12, 20));
    window.draw(skyGradientTop);
    window.draw(skyGradientBottom);

    for (const auto& star : backgroundStars) {
        window.draw(star);
    }
    
    // Draw arena
    window.draw(ground);
    window.draw(groundDetail);
    window.draw(leftWall);
    window.draw(rightWall);
    
    // Draw particles (behind players)
    particleSystem.draw(window);
    
    // Draw players
    window.draw(*player);
    window.draw(*enemy);

    if (showHitboxDebug) {
        const sf::FloatRect pHurt = player->getHitbox();
        const sf::FloatRect eHurt = enemy->getHitbox();

        sf::RectangleShape pHurtRect;
        pHurtRect.setPosition(pHurt.left, pHurt.top);
        pHurtRect.setSize(sf::Vector2f(pHurt.width, pHurt.height));
        pHurtRect.setFillColor(sf::Color(90, 150, 255, 40));
        pHurtRect.setOutlineThickness(1.0f);
        pHurtRect.setOutlineColor(sf::Color(120, 170, 255));
        window.draw(pHurtRect);

        sf::RectangleShape eHurtRect;
        eHurtRect.setPosition(eHurt.left, eHurt.top);
        eHurtRect.setSize(sf::Vector2f(eHurt.width, eHurt.height));
        eHurtRect.setFillColor(sf::Color(255, 120, 120, 40));
        eHurtRect.setOutlineThickness(1.0f);
        eHurtRect.setOutlineColor(sf::Color(255, 150, 150));
        window.draw(eHurtRect);

        if (player->isAttacking()) {
            sf::FloatRect pAtk = player->getAttackHitbox();
            if (pAtk.width > 0.0f && pAtk.height > 0.0f) {
                sf::RectangleShape pAtkRect;
                pAtkRect.setPosition(pAtk.left, pAtk.top);
                pAtkRect.setSize(sf::Vector2f(pAtk.width, pAtk.height));
                pAtkRect.setFillColor(sf::Color(120, 255, 160, 55));
                pAtkRect.setOutlineThickness(1.0f);
                pAtkRect.setOutlineColor(sf::Color(160, 255, 190));
                window.draw(pAtkRect);
            }
        }

        if (enemy->isAttacking()) {
            sf::FloatRect eAtk = enemy->getAttackHitbox();
            if (eAtk.width > 0.0f && eAtk.height > 0.0f) {
                sf::RectangleShape eAtkRect;
                eAtkRect.setPosition(eAtk.left, eAtk.top);
                eAtkRect.setSize(sf::Vector2f(eAtk.width, eAtk.height));
                eAtkRect.setFillColor(sf::Color(255, 210, 120, 55));
                eAtkRect.setOutlineThickness(1.0f);
                eAtkRect.setOutlineColor(sf::Color(255, 225, 150));
                window.draw(eAtkRect);
            }
        }
    }
    
    // Draw UI
    drawUI();
    
    window.display();
}

void Game::drawUI() {
    // Health bars with improved visuals
    float barWidth = 250.0f;
    float barHeight = 25.0f;
    
    // Player health bar (top left) with border
    sf::RectangleShape playerBorder(sf::Vector2f(barWidth + 4, barHeight + 4));
    playerBorder.setFillColor(sf::Color(30, 30, 30));
    playerBorder.setPosition(8, 8);
    window.draw(playerBorder);
    
    sf::RectangleShape playerHealthBg(sf::Vector2f(barWidth, barHeight));
    playerHealthBg.setFillColor(sf::Color(60, 60, 60));
    playerHealthBg.setPosition(10, 10);
    window.draw(playerHealthBg);
    
    float playerHealthPercent = player->getHealth() / 100.0f;
    sf::RectangleShape playerHealthBar(sf::Vector2f(barWidth * playerHealthPercent, barHeight));
    // Gradient color based on health
    if (playerHealthPercent > 0.6f) {
        playerHealthBar.setFillColor(sf::Color(80, 200, 120));
    } else if (playerHealthPercent > 0.3f) {
        playerHealthBar.setFillColor(sf::Color(220, 200, 80));
    } else {
        playerHealthBar.setFillColor(sf::Color(220, 80, 80));
    }
    playerHealthBar.setPosition(10, 10);
    window.draw(playerHealthBar);
    
    // Enemy health bar (top right)
    sf::RectangleShape enemyBorder(sf::Vector2f(barWidth + 4, barHeight + 4));
    enemyBorder.setFillColor(sf::Color(30, 30, 30));
    enemyBorder.setPosition(ARENA_WIDTH - barWidth - 12, 8);
    window.draw(enemyBorder);
    
    sf::RectangleShape enemyHealthBg(sf::Vector2f(barWidth, barHeight));
    enemyHealthBg.setFillColor(sf::Color(60, 60, 60));
    enemyHealthBg.setPosition(ARENA_WIDTH - barWidth - 10, 10);
    window.draw(enemyHealthBg);
    
    float enemyHealthPercent = enemy->getHealth() / 100.0f;
    sf::RectangleShape enemyHealthBar(sf::Vector2f(barWidth * enemyHealthPercent, barHeight));
    if (enemyHealthPercent > 0.6f) {
        enemyHealthBar.setFillColor(sf::Color(220, 100, 100));
    } else if (enemyHealthPercent > 0.3f) {
        enemyHealthBar.setFillColor(sf::Color(220, 150, 80));
    } else {
        enemyHealthBar.setFillColor(sf::Color(150, 50, 50));
    }
    enemyHealthBar.setPosition(ARENA_WIDTH - barWidth - 10, 10);
    window.draw(enemyHealthBar);
    
    // Player labels
    sf::Text playerLabel;
    playerLabel.setFont(font);
    playerLabel.setCharacterSize(18);
    playerLabel.setFillColor(sf::Color(150, 200, 255));
    playerLabel.setString("PLAYER");
    playerLabel.setPosition(10, 38);
    window.draw(playerLabel);
    
    sf::Text enemyLabel;
    enemyLabel.setFont(font);
    enemyLabel.setCharacterSize(18);
    enemyLabel.setFillColor(sf::Color(255, 150, 150));
    enemyLabel.setString("ENEMY");
    enemyLabel.setPosition(ARENA_WIDTH - 80, 38);
    window.draw(enemyLabel);

    std::string attackStyle = "Slash";
    if (player->getAttackType() == AttackType::UP_SLASH) {
        attackStyle = "Up Slash";
    } else if (player->getAttackType() == AttackType::DOWN_SLASH) {
        attackStyle = "Down Slash";
    }
    std::ostringstream comboStream;
    comboStream << "Combo x" << player->getComboCount() << " | Style: " << attackStyle;
    comboText.setString(comboStream.str());
    window.draw(comboText);
    
    // Controls hint with background
    sf::RectangleShape controlsBg(sf::Vector2f(700, 30));
    controlsBg.setFillColor(sf::Color(0, 0, 0, 150));
    controlsBg.setPosition(10, ARENA_HEIGHT - 40);
    window.draw(controlsBg);
    
    sf::Text controlsText;
    controlsText.setFont(font);
    controlsText.setCharacterSize(16);
    controlsText.setFillColor(sf::Color(200, 200, 200));
    controlsText.setString("A/D: Move | Space: Jump | Shift: Dash | W/S + LMB: Up/Down Slash | J: Attack | ESC: Quit | R: Restart");
    controlsText.setPosition(20, ARENA_HEIGHT - 35);
    window.draw(controlsText);
    
    // Game over screen
    if (gameOver) {
        // Dark overlay
        sf::RectangleShape overlay(sf::Vector2f(ARENA_WIDTH, ARENA_HEIGHT));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);
        
        // Game over background
        sf::RectangleShape textBg(sf::Vector2f(500, 200));
        textBg.setFillColor(sf::Color(30, 30, 40, 230));
        textBg.setOutlineColor(sf::Color(100, 100, 120));
        textBg.setOutlineThickness(3);
        textBg.setPosition(350, 200);
        window.draw(textBg);
        
        window.draw(gameOverText);
        window.draw(restartText);
    }
}
