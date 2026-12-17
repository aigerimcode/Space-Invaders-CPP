#include "UFO.h"

#include <cstdlib> 


// Constructor
UFO::UFO(const sf::Texture& texture, float x, float y)
    : texture(texture), alive(true),  moveSpeed(1.0f)
{
    this->sprite.setTexture(texture);
    this->sprite.setPosition(x, y);
    this->sprite.setScale(1.5f, 1.5f);
}

// UFO's movement and collision
void UFO::update() {
    if (!this->alive) {

        return;  
    }


    float windowWidth = 800; // Replace 800 with your actual window width
    float ufoWidth = this->sprite.getGlobalBounds().width;

    // UFO Boundary Collision

    // Left collision
    if (this->sprite.getPosition().x < 0.f) {
        this->sprite.setPosition(0.f, this->sprite.getPosition().y);
        moveSpeed = -moveSpeed; // Reverse direction
    }
    // Right collision
    else if (this->sprite.getPosition().x + ufoWidth >= windowWidth) {
        this->sprite.setPosition(windowWidth - ufoWidth, this->sprite.getPosition().y);
        moveSpeed = -moveSpeed; // Reverse direction
    }

    // Move the UFO
    this->sprite.move(moveSpeed, 0);

    //  if (!this->alive) return;  // Skip update if the UFO is destroyed

}

//Draws the UFO on the screen
void UFO::render(sf::RenderWindow& window) {
    if (!this->alive) return;  // Skip rendering if the UFO is destroyed
       window.draw(this->sprite);




}

sf::FloatRect UFO::getBounds() const {
    return this->sprite.getGlobalBounds();
}


// Determines if the UFO can shoot based on a random chance 
bool UFO::canShoot() {
    if (!this->alive) return false; // Prevent shooting if the UFO is dead
    if (shootClock.getElapsedTime().asSeconds() > shootInterval) {
        int r = rand() % 100; // Random number 
        if (r == 50) { // 0.5% chance to shoot
            return true;
        }
    }
    return false;
}

sf::Vector2f UFO::getPosition() const {
    return this->sprite.getPosition();
}

void UFO::resetShootTimer() {
    shootClock.restart();
}

void UFO::move(float offsetX) {
    this->sprite.move(offsetX, 0);
}

//Method to check if UFO is dead
void UFO::kill() {
    this->alive = false;
}

// Method to check if the UFO is alive
bool UFO::isAlive() const {
    return this->alive;
}

