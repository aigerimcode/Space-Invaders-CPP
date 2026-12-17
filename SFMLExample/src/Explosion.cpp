#include "Explosion.h"

//Constructor
Explosion::Explosion(sf::Texture* texture, sf::Vector2f position)
    : frameCount(5), animationSpeed(0.1f), elapsedTime(0.f) {
    this->sprite.setTexture(*texture);
    frameRect = sf::IntRect(0, 0, 64, 64); // Assuming each frame is 64x64
    this->sprite.setTextureRect(frameRect);
    this->sprite.setPosition(position);
}

void Explosion::update() {
    elapsedTime += animationSpeed;
    if (elapsedTime >= 1.0f) {
        elapsedTime = 0.f;
        frameRect.left += 64; // Move to the next frame
        if (frameRect.left >= 64 * frameCount) {
            frameRect.left = 0; // Loop back to the start
        }
        sprite.setTextureRect(frameRect);
    }
}
// Destructor 
Explosion::~Explosion() {
}

//Draw Explosion to Screen
void Explosion::render(sf::RenderWindow& window) {
    window.draw(sprite);
}

bool Explosion::isFinished() const {
    return frameRect.left == 0 && elapsedTime == 0.f;
}
