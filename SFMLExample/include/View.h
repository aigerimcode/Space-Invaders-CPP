#pragma once
#include <SFML/Graphics.hpp>
#include<map>
#include<string>
#include<sstream>
#include"Player.h"
#include"Bullet.h"
#include "Invaders.h"
#include <vector>
#include "Explosion.h"
#include "Shield.h"
#include "LevelManager.h"
#include <SFML/Audio.hpp>
#include "UFO.h"
#include "Console.h"
#include "Model.h"



class View
{
private:

	//Window
	sf::RenderWindow* window;
	Console* console;
	Model* model;
	
	void initConsole();
	void initModel();

	
	
	//Background
	sf::Texture worldBackgroundTextures[1];
	sf::Sprite worldBackground;

	//gameOver background
	sf::RectangleShape gameOverBackground;

	//GUI
	sf::Font font;
	sf::Font pixelFont;
	sf::Text pointText;
	sf::Text highScoreText;
	sf::Text levelText;

	//game over icon
	bool gameOver;
	sf::Text gameOverText;

	// Start screen
	bool gameStarted = false;

	sf::Text titleText;
	sf::RectangleShape startButton;
	sf::Text startButtonText;

	sf::Text currentScoreText;
	sf::Text lastScoreText;

	int lastScore = 0;

	// In-game menu button
	sf::RectangleShape menuButton;
	sf::Text menuButtonText;

	//Systems
	unsigned points;

	//Resources
	std::map <std::string, sf::Texture*> textures;
	std::vector<Bullet*> bullets;
	std::vector<Shield*> shields;

	//vector Invaders
	std::vector<Invaders*> invaders;

	//Player
	Player* player;

	//vector Explosion
	std::vector<Explosion*> explosions;

	//lives
	sf::Text livesText;
	int lives; // Number of lives remaining


	//Manages level
	LevelManager levelManager;


	//background Sound
	sf::Music backgroundMusic;

	void initBackgroundMusic();

	//Sound buffer and sound for the bullet shooting
	sf::SoundBuffer shootBuffer;
	sf::Sound shootSound;


	// Sound buffer and sound for the explosion
	sf::SoundBuffer explosionBuffer;
	sf::Sound explosionSound;

	//
	sf::SoundBuffer playerHitBuffer;
	sf::Sound playerHitSound;

	sf::SoundBuffer invaderShootBuffer;
	sf::Sound invaderShootSound;

	// Power-up collection sounds
	sf::SoundBuffer extraLifeBuffer;
	sf::Sound extraLifeSound;

	sf::SoundBuffer tripleShotBuffer;
	sf::Sound tripleShotSound;

	sf::SoundBuffer levelCompleteBuffer;
	sf::Sound levelCompleteSound;

	//game over sound 
	sf::SoundBuffer gameOverBuffer;
	sf::Sound gameOverSound;

	//button play again
	sf::RectangleShape playAgainButton;
	sf::Text playAgainText;

	sf::SoundBuffer ufoHitBuffer;
	sf::Sound ufoHitSound;

	sf::SoundBuffer invaderMoveBuffer;
	sf::Sound invaderMoveSound;

	sf::Texture heartTexture;
	sf::Sprite heartSprites[5];

	// Pause menu
	bool menuOpen = false;

	sf::RectangleShape menuBackground;
	sf::RectangleShape resumeButton;
	sf::RectangleShape instructionsButton;
	sf::RectangleShape aboutButton;
	sf::RectangleShape startAgainButton;

	sf::Text resumeText;
	sf::Text instructionsText;
	sf::Text aboutText;
	sf::Text startAgainText;

	// Instructions screen
	bool instructionsOpen = false;

	sf::Text instructionsTitle;
	sf::Text instructionsContent;

	// About screen
	bool aboutOpen = false;

	sf::Text aboutTitle;
	sf::Text aboutContent;

	sf::RectangleShape backButton;
	sf::Text backButtonText;

	
	


	//ufo
	UFO* ufo; // Pointer to UFO object
	sf::Texture ufoTexture;

	bool powerUpBulletFired;
	int invaderKillCount;
	int totalInvaders;
	void initLevel();
	void checkLevelCompletion();

	//private functions to initialize
	void initWindow();
	void showLoadingScreen();
	void initTextures();
	void initPlayer();
	void initInvaders();
	void initWorld();
	void updateWorldBackground();
	void initGUI();
	void initSystems();
	void initUFO();
	void playGameOverSound();
	void restartGame();
	void clearGameObjects();


public:
	View();
	virtual ~View();

	void updateInvaderShooting();
	void updateInvadersSpeed();
	void nextLevel();
	void addBullet(Bullet* bullet);
	void run();
	void updatePollEvents();
	void updateInput();
	void updateGUI();
	void updateBullets();
	void updateWorld();
	void updateCollision();
	void update();
	void updateEnemiesAndFight();
	void updateUFO();

	//Draw to window
	void render();
	void renderWorld();
	void renderGUI();
	void renderUFO();
};

