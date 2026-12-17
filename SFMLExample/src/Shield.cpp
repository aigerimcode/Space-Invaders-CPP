#include "Shield.h"


// Constructor
Shield::Shield(sf::Texture& texture, sf::Vector2f position)
// : shieldProtectionAccount(3)  // For example, 3 protection hits


{
    this->sprite.setTexture(texture);
    this->sprite.setPosition(position);
    this->sprite.setOrigin(texture.getSize().x / 2.f, texture.getSize().y / 2.f);
    this->health = 20;  // Set the initial health value (adjust as needed)
}

// Destructor
Shield::~Shield() {

    // Texture is not deleted because it was not created here, just referenced
}

// Decreases the shield's health 
void Shield::takeDamage(int damage) {
    this->health -= damage;
}

// Returns whether the shield is destroyed
bool Shield::isDestroyed() const {
    return this->health <= 0;
}

// Reduces the shield's protection
void Shield::shieldProtection() {
    if (shieldProtectionAccount > 0) {
        shieldProtectionAccount--;
    }
}

// Returns the number of shield protections
int Shield::shieldProtectionNumber() const {
    return shieldProtectionAccount;
}

// Checks if the shield is still within the bounds of the screen
bool Shield::isOnScreen(const sf::RenderWindow& window) const {
    return (sprite.getPosition().x > 0 && sprite.getPosition().x < window.getSize().x);
}

// Updates the shield's state
void Shield::update() {
    // Implement any shield-specific logic here (e.g., movement, damage, etc.)
}

// Returns the global bounds of the shield
sf::FloatRect Shield::getBounds() const {
    return this->sprite.getGlobalBounds();
}

// Renders the shield on the screen
void Shield::render(sf::RenderWindow& window) {

    if (this->health > 0)  // Only render if shield is still active
        window.draw(this->sprite);
}
