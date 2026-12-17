#ifndef SHIELD_H
#define SHIELD_H

#include <SFML/Graphics.hpp>

class Shield {
public:
    Shield(sf::Texture& texture, sf::Vector2f position);
    ~Shield(); // Destructor declaration
    // Method to take damage
    void takeDamage(int damage);

    // Method to check if the shield is still active
    bool isDestroyed() const;

    void shieldProtection();
    int shieldProtectionNumber() const;
    bool isOnScreen(const sf::RenderWindow& window) const;

    void update();
    void render(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;

private:
    sf::Sprite sprite;
    int shieldProtectionAccount;
    int health;
};

#endif
