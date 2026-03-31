#include "HumanPlayer.hpp"

HumanPlayer::HumanPlayer(sf::Color color, sf::Vector2f startPos) 
    : Player(color, startPos) {
}

void HumanPlayer::handleInput() {
    // Reset horizontal velocity if not dashing or in hitstun
    if (state != PlayerState::DASHING && state != PlayerState::HITSTUN) {
        velocity.x = 0.0f;
    }
    
    // Movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        moveRight();
    }
    
    // Jump (edge-triggered)
    bool jumpPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    if (jumpPressed && !jumpWasPressed) {
        jump();
    }
    jumpWasPressed = jumpPressed;
    
    // Dash
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::RShift)) {
        dash();
    }
    
    // Directional attack intent: W = up slash, S = down slash.
    int attackY = 0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        attackY = 1;
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        attackY = -1;
    }
    setAttackInputDirection(attackY);

    // Attack (edge-triggered), supports mouse and keyboard.
    bool attackPressed = sf::Mouse::isButtonPressed(sf::Mouse::Left) ||
                         sf::Keyboard::isKeyPressed(sf::Keyboard::J);
    if (attackPressed && !attackWasPressed) {
        attack();
    }
    attackWasPressed = attackPressed;
}
