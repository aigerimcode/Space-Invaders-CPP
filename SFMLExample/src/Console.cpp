#include "Console.h"
#include "MoveLeftCommand.h"
#include "MoveRightCommand.h"
#include "ShootCommand.h"
#include <SFML/Audio.hpp>
// Constructor
Console::Console(sf::RenderWindow* window, Player* player,
    std::vector<Bullet*>& bullets,
    std::map<std::string, sf::Texture*>& textures,
    sf::Sound& shootSound,
    bool isAutomatic)
    : window(window),
    player(player),
    bullets(bullets),
    textures(textures),
    shootSound(shootSound),
    isAutomatic(isAutomatic),
    autoController(nullptr)
{



    if (isAutomatic) {
        autoController = new AutomaticController(player, bullets, textures);
    }
    else {
        initializeCommands();
    }
}

// Destructor
Console::~Console() {
    delete autoController;
    for (auto& pair : commandMap) {
        delete pair.second;
    }
}

// Update poll events
void Console::updatePollEvents() {
    // Window events are handled by View.
}
/*
void Console::updatePollEvents() {
    sf::Event e;
    while (this->window->pollEvent(e)) {
        if (e.type == sf::Event::Closed)
            this->window->close();
        if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)
            this->window->close();
    }
}
*/

// Update input handling
void Console::updateInput() {
    if (isAutomatic) {
        autoController->update();
    }
    else {
        for (auto& pair : commandMap) {
            if (sf::Keyboard::isKeyPressed(pair.first)) {
                pair.second->execute();
            }
        }
    }
}

// Helper method to initialize commands
void Console::initializeCommands() {
    commandMap[sf::Keyboard::A] = new MoveLeftCommand(player);
    commandMap[sf::Keyboard::D] = new MoveRightCommand(player);
    commandMap[sf::Keyboard::Space] = new ShootCommand(player, bullets, textures, shootSound);
}
