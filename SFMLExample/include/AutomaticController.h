#pragma once
#include "Player.h"
#include "Bullet.h"
#include <vector>
#include <map>
#include <string>
#include <SFML/Graphics.hpp>
//#include <SFML/Audio.hpp>

class AutomaticController {
public:
    // Constructor
    AutomaticController(Player* player, std::vector<Bullet*>& bullets,
        std::map<std::string, sf::Texture*>& textures);

    // Method to update movement and shooting
    void update();

private:
    Player* player;
    std::vector<Bullet*>& bullets;
    std::map<std::string, sf::Texture*>& textures;
    //sf::Sound& shootSound;

    sf::Clock movementClock;
    sf::Clock shootingClock;

    // Methods for automatic movement and shooting
    void moveAutomatically();
    void shootAutomatically();
};
