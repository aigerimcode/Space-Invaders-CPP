#pragma once
#include <SFML/Graphics.hpp>

class Explosion {
public:
    Explosion(sf::Texture* texture, sf::Vector2f position);
    void update();
    void render(sf::RenderWindow& window);
    bool isFinished() const;
    // Destructor
    ~Explosion();
private:
    sf::Sprite sprite;
    sf::IntRect frameRect;
    int frameCount;
    float animationSpeed;
    float elapsedTime;
};
