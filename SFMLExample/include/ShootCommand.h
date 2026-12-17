#pragma once

#include "Command.h"
#include "Player.h"
#include "Bullet.h"
#include <vector>
#include <map>
#include <SFML/Audio.hpp>

class ShootCommand : public Command {
public:
    ShootCommand(Player* player, std::vector<Bullet*>& bullets,
        std::map<std::string, sf::Texture*>& textures,
        sf::Sound& shootSound);

    virtual void execute() override;

private:
    Player* player;
    std::vector<Bullet*>& bullets;
    std::map<std::string, sf::Texture*>& textures;
    sf::Sound& shootSound;
};