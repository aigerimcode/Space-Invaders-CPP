#ifndef UFO_H
#define UFO_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Bullet.h"


//class Game;

class UFO {
public:
    UFO(const sf::Texture& texture, float x, float y);

    // Update the UFO
    void update();

    // Render the UFO
    void render(sf::RenderWindow& window);

    // Method to get the bounds of the UFO
    sf::FloatRect getBounds() const;
    void move(float offsetX);

    bool canShoot();
    void resetShootTimer();
    sf::Vector2f getPosition() const;

    //method to kill ufo
    void kill();

    // Method to check if the UFO is alive
    bool isAlive() const;

private:
    sf::Texture texture;
    bool alive;
    float moveSpeed;
    sf::Sprite sprite;
    
    

// Clock to track shooting time
    sf::Clock shootClock; 
    float shootInterval = 2.0f;
   
};

#endif // UFO_H
