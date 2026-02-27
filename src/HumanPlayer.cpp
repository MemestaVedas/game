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
    
    // Jump
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        jump();
    }
    
    // Dash
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || 
        sf::Keyboard::isKeyPressed(sf::Keyboard::RShift)) {
        dash();
    }
    
    // Attack
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        attack();
    }
}
