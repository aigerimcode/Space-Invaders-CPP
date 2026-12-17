#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <vector>
#include "Command.h"
#include "Player.h"
#include "Bullet.h"
#include "AutomaticController.h"

class Console {
public:
    // Constructor
    Console(sf::RenderWindow* window, Player* player,
        std::vector<Bullet*>& bullets,
        std::map<std::string, sf::Texture*>& textures,
        sf::Sound& shootSound,
        bool isAutomatic = false);

    // Destructor
    ~Console();

    // Update methods
    void updatePollEvents();
    void updateInput();

private:
    sf::RenderWindow* window;
    Player* player;
    std::vector<Bullet*>& bullets;
    std::map<std::string, sf::Texture*>& textures;
    sf::Sound& shootSound;

    bool isAutomatic;
    AutomaticController* autoController;
    std::map<sf::Keyboard::Key, Command*> commandMap;

// Helper method to initialize commands
    void initializeCommands();  
};
