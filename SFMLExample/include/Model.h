#pragma once

#include "Player.h"
#include "Bullet.h"
#include "UFO.h"
#include <vector>
#include <map>
#include <SFML/Graphics.hpp>
#include "LevelManager.h"
#include "InvaderBullet.h"


class Model {
public:
    // Constructor
    Model(Player* player, std::vector<Bullet*>& bullets, std::map<std::string, sf::Texture*>& textures, UFO* ufo, sf::RenderWindow* window);

    // Method to update the UFO
    void updateUFO();

    // Method to update bullets
    void updateBullets();

    void setUFO(UFO* ufo);

private:
    Player* player;
    std::vector<Bullet*>& bullets;
    std::map<std::string, sf::Texture*>& textures;
    sf::RenderWindow* window;
    UFO* ufo;
    int ufoKillCount = 0;
    bool ufoDeathHandled = false;
};
