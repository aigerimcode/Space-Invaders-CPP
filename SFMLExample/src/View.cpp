#include "View.h"
#include "LevelManager.h"
#include "Invaders.h"
#include <iostream>
#include <algorithm>

//initialize Window
void View::initWindow()
{
	this->window = new sf::RenderWindow(
		sf::VideoMode(800, 600),
		"Space Invader",
		sf::Style::Close | sf::Style::Titlebar
	);

	this->window->setFramerateLimit(144);
	this->window->setVerticalSyncEnabled(false);

	// Display black immediately instead of a white window
	this->window->clear(sf::Color::Black);
	this->window->display();
}

void View::showLoadingScreen()
{
	sf::Font loadingFont;

	if (!loadingFont.loadFromFile("Fonts/PixellettersFull.ttf"))
	{
		std::cerr << "Could not load loading screen font!" << std::endl;
		return;
	}

	sf::Text title;
	title.setFont(loadingFont);
	title.setString("SPACE INVADERS");
	title.setCharacterSize(50);
	title.setFillColor(sf::Color::Green);

	sf::FloatRect titleBounds = title.getLocalBounds();
	title.setOrigin(
		titleBounds.left + titleBounds.width / 2.f,
		titleBounds.top + titleBounds.height / 2.f
	);

	title.setPosition(
		this->window->getSize().x / 2.f,
		250.f
	);

	sf::Text loading;
	loading.setFont(loadingFont);
	loading.setString("LOADING...");
	loading.setCharacterSize(25);
	loading.setFillColor(sf::Color::White);

	sf::FloatRect loadingBounds = loading.getLocalBounds();
	loading.setOrigin(
		loadingBounds.left + loadingBounds.width / 2.f,
		loadingBounds.top + loadingBounds.height / 2.f
	);

	loading.setPosition(
		this->window->getSize().x / 2.f,
		350.f
	);

	this->window->clear(sf::Color::Black);
	this->window->draw(title);
	this->window->draw(loading);
	this->window->display();
}
//initialize Texture
void View::initTextures()
{
	//  load a special texture for the extra life power-up 
	this->textures["POWER_UP"] = new sf::Texture();
	if (!this->textures["POWER_UP"]->loadFromFile("Texture/live.png")) {
		std::cerr << "Failed to load power-up bullet texture" << std::endl;
	}

	//  load a special texture for the triple shot power-up 
	this->textures["POWER_UP_BULLET"] = new sf::Texture();
	if (!this->textures["POWER_UP_BULLET"]->loadFromFile("Texture/triple_shot.png")) {
		std::cerr << "Failed to load power-up bullet texture" << std::endl;
	}

	//load player bullet
	this->textures["BULLET"] = new sf::Texture();
	this->textures["BULLET"]->loadFromFile("Texture/bullet.png");
	//load to texture firingBullet

	// Load texture for invader bullets
	this->textures["INVADER_BULLET"] = new sf::Texture();
	if (!this->textures["INVADER_BULLET"]->loadFromFile("Texture/i_bullet.png")) {
		std::cerr << "Failed to load invader bullet texture" << std::endl;
	}

	// Load texture for UFO bullets
	this->textures["UFO_BULLET"] = new sf::Texture();
	if (!this->textures["UFO_BULLET"]->loadFromFile("Texture/in_bullet.png")) {
		std::cerr << "Failed to load ufo bullet texture" << std::endl;
	}

	//Load explosion Texture
	this->textures["EXPLOSION"] = new sf::Texture();
	if (!this->textures["EXPLOSION"]->loadFromFile("Texture/Explosion.png")) {
		std::cerr << "Failed to load explosion texture" << std::endl;
	}

	//Load Shield Texture
	this->textures["SHIELD"] = new sf::Texture();
	if (!this->textures["SHIELD"]->loadFromFile("Texture/Shield.png")) {
		std::cerr << "Failed to load shield texture" << std::endl;
	}

}

//initialize LeveL
void View::initLevel() {
	this->invaders.clear(); // Clear previous invaders
	this->powerUpBulletFired = false;
	this->bullets.clear();
	this->invaderKillCount = 0;

	// Set the total number of invaders based on the current level
	int level = this->levelManager.getCurrentLevel();
	this->totalInvaders = 40 * level; // Example: 10 invaders per level

	// Reinitialize invaders with updated speed from the level manager
	for (int i = 0; i < 10; ++i) {
		Invaders* redInvader = new Invaders(InvaderType::RED);
		redInvader->setSpeed(levelManager.getInvaderSpeed());
		redInvader->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 100.f));
		redInvader->setShootIntervalBasedOnLevel(level);
		this->invaders.push_back(redInvader);

		Invaders* yellowInvader = new Invaders(InvaderType::YELLOW);
		yellowInvader->setSpeed(levelManager.getInvaderSpeed());
		yellowInvader->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 140.f));
		yellowInvader->setShootIntervalBasedOnLevel(level);
		this->invaders.push_back(yellowInvader);

		Invaders* greenInvader = new Invaders(InvaderType::BLUE);
		greenInvader->setSpeed(levelManager.getInvaderSpeed());
		greenInvader->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 180.f));
		greenInvader->setShootIntervalBasedOnLevel(level);
		this->invaders.push_back(greenInvader);

		// Fourth row - RED invaders
		Invaders* redInvader2 = new Invaders(InvaderType::RED);
		redInvader2->setSpeed(levelManager.getInvaderSpeed());
		redInvader2->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 220.f));
		redInvader2->setShootIntervalBasedOnLevel(level);
		this->invaders.push_back(redInvader2);
	}

	// Reinitialize the UFO for the new level
	this->initUFO();
	
}

//initialize Player
void View::initPlayer()
{
	// Create the player only if it does not exist
	if (this->player == nullptr)
	{
		this->player = new Player();
	}

	Shield* shieldCenter = new Shield(*this->textures["SHIELD"], sf::Vector2f(400.f, 500.f));
	Shield* shieldLeft = new Shield(*this->textures["SHIELD"], sf::Vector2f(200.f, 500.f));
	Shield* shieldRight = new Shield(*this->textures["SHIELD"], sf::Vector2f(600.f, 500.f));

	this->shields.push_back(shieldCenter);
	this->shields.push_back(shieldLeft);
	this->shields.push_back(shieldRight);
}

//initialize Background
void View::initWorld()
{
	if (!this->worldBackgroundTextures[0].loadFromFile("Texture/sp1.jpg"))
	{
		std::cerr << "ERROR::GAME::Could not load background texture\n";
	}

	this->worldBackground.setTexture(this->worldBackgroundTextures[0]);
}

//initialize background Sound
void View::initBackgroundMusic()
{
	if (!this->backgroundMusic.openFromFile("Sound/space.wav"))
	{
		std::cerr << "ERROR::GAME::INITBACKGROUND::Failed to load background music" << std::endl;
	}
	else
	{
		this->backgroundMusic.setLoop(true);
 	    this->backgroundMusic.setVolume(30);
		this->backgroundMusic.play();
	}
}
//initialize UFO Texture
void View::initUFO()
{
	if (!this->ufoTexture.loadFromFile("Texture/ufo.png"))
	{
		std::cerr << "Failed to load UFO texture" << std::endl;
	}
	else
	{
		this->ufo = new UFO(this->ufoTexture, 400.f, 50.f);
		this->ufo->resetShootTimer();

		// Update Model with the new UFO
		if (this->model != nullptr)
		{
			this->model->setUFO(this->ufo);
		}
	}
}

//initialize invaders (red,green,yellow)
void View::initInvaders()
{

	for (std::size_t i = 0; i < 10; ++i) {
		Invaders* redInvader = new Invaders(InvaderType::RED);
		redInvader->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 100.f));  // Adjust spacing and position
		this->invaders.push_back(redInvader);

		Invaders* yellowInvader = new Invaders(InvaderType::YELLOW);
		yellowInvader->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 140.f));  // Adjust spacing and position
		this->invaders.push_back(yellowInvader);

		Invaders* greenInvader = new Invaders(InvaderType::BLUE);
		greenInvader->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 180.f));  // Adjust spacing and position
		this->invaders.push_back(greenInvader);

		// Fourth row - RED invaders
		Invaders* redInvader2 = new Invaders(InvaderType::RED);
		redInvader2->setInvaderPos(sf::Vector2f(50.f + i * 60.f, 220.f));
		this->invaders.push_back(redInvader2);
	}

	// Set totalInvaders to the number of invaders created
	this->totalInvaders = this->invaders.size();
}


//initializes Console, comment out true for Agent to play automatically
void View::initConsole() {
	this->console = new Console(

		this->window,
		this->player,
		this->bullets,
		this->textures,
		this->shootSound,
		//comment out true to set AutomaticController on

		//true  
		false
	);
}

//initializes Model
void View::initModel() {
	this->model = new Model(
		this->player,
		this->bullets,
		this->textures,
		this->ufo,
		this->window
	);
}

void View::checkLevelCompletion() {
	if (this->invaders.empty()) {
		//levelManager.nextLevel();
		this->nextLevel();
		// Define a black background that covers the entire window
		sf::RectangleShape background(sf::Vector2f(this->window->getSize().x, this->window->getSize().y));
		background.setFillColor(sf::Color::Black);

		// Define the level-up text
		sf::Text levelText;
		levelText.setFont(this->font); // Ensure you have a font loaded in your game
		levelText.setString(" Level " + std::to_string(levelManager.getCurrentLevel()));
		levelText.setCharacterSize(70); // Set the text size
		levelText.setFillColor(sf::Color::White); // Set the text color
		levelText.setStyle(sf::Text::Bold); // Optional: make the text bold

		// Center the text in the window
		sf::FloatRect textRect = levelText.getLocalBounds();
		levelText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
		levelText.setPosition(sf::Vector2f(this->window->getSize().x / 2.0f, this->window->getSize().y / 2.0f));

		// Render the black background and level-up text
		this->window->clear(); // Clear the window
		this->window->draw(background); // Draw the black background
		this->window->draw(levelText); // Draw the level-up text
		this->window->display(); // Display everything on the screen

		sf::sleep(sf::seconds(2)); // Pause before starting the next level
		initLevel();
	}
}

void View::initSystems()
{
	this->points = 0;
	this->invaderKillCount = 0;
}

void View::initGUI()
{

	//Load Font
	if (!this->font.loadFromFile("Fonts/PixellettersFull.ttf"))
		std::cout << "ERROR::GAME::Failed to load font" << "\n";

	
	// Init point text
	this->pointText.setFont(this->font);
	this->pointText.setCharacterSize(40);
	this->pointText.setFillColor(sf::Color::White);
	this->pointText.setStyle(sf::Text::Bold);
	this->pointText.setString("Points: 0");

	//game over
	this->gameOverText.setFont(this->font);
	this->gameOverText.setCharacterSize(100);
	this->gameOverText.setFillColor(sf::Color::Red);
	this->gameOverText.setString("Game Over");


	// Play Again button
	this->playAgainButton.setSize(sf::Vector2f(250.f, 70.f));
	this->playAgainButton.setFillColor(sf::Color(50, 150, 50));
	this->playAgainButton.setPosition(
		this->window->getSize().x / 2.f - 125.f,
		this->window->getSize().y / 2.f + 100.f
	);

	// Play Again text
	this->playAgainText.setFont(this->font);
	this->playAgainText.setString("PLAY AGAIN");
	this->playAgainText.setCharacterSize(30);
	this->playAgainText.setStyle(sf::Text::Bold);
	this->playAgainText.setFillColor(sf::Color::White);

	sf::FloatRect buttonTextBounds = this->playAgainText.getLocalBounds();

	this->playAgainText.setOrigin(
		buttonTextBounds.left + buttonTextBounds.width / 2.f,
		buttonTextBounds.top + buttonTextBounds.height / 2.f
	);

	this->playAgainText.setPosition(
		this->playAgainButton.getPosition().x + 125.f,
		this->playAgainButton.getPosition().y + 35.f
	);

	// Current score text ...
	this->currentScoreText.setFont(this->font);
	this->currentScoreText.setCharacterSize(35);
	this->currentScoreText.setFillColor(sf::Color::White);
	this->currentScoreText.setStyle(sf::Text::Bold);

	// Last score text ...
	this->lastScoreText.setFont(this->font);
	this->lastScoreText.setCharacterSize(35);
	this->lastScoreText.setFillColor(sf::Color::White);
	this->lastScoreText.setStyle(sf::Text::Bold);

	

	// Init level text
	this->levelText.setFont(this->font);
	this->levelText.setCharacterSize(40);
	this->levelText.setFillColor(sf::Color::White);
	this->levelText.setStyle(sf::Text::Bold);
	this->levelText.setString("Level " + std::to_string(levelManager.getCurrentLevel()));

	// Position in the bottom-left corner
	this->levelText.setPosition(
		20.f,
		this->window->getSize().y - 60.f
	);

	// Center the text
	// Center Game Over text and move it to the top
	sf::FloatRect textBounds = this->gameOverText.getLocalBounds();

	this->gameOverText.setOrigin(
		textBounds.left + textBounds.width / 2.f,
		textBounds.top + textBounds.height / 2.f
	);

	this->gameOverText.setPosition(
		this->window->getSize().x / 2.f,
		100.f
	);


	this->gameOver = false; // Game is not over initially

	// Create black square background for the game over screen
	this->gameOverBackground.setSize(sf::Vector2f(this->window->getSize().x, this->window->getSize().y));
	this->gameOverBackground.setFillColor(sf::Color::Black); // Black with some transparency

	this->lives = 3; // Initialize lives


	// SPACE INVADERS title
	this->titleText.setFont(this->font);
	this->titleText.setString("SPACE INVADERS");
	this->titleText.setCharacterSize(80);
	this->titleText.setFillColor(sf::Color::Green);

	sf::FloatRect titleBounds = this->titleText.getLocalBounds();
	this->titleText.setOrigin(
		titleBounds.left + titleBounds.width / 2.f,
		titleBounds.top + titleBounds.height / 2.f
	);

	this->titleText.setPosition(
		this->window->getSize().x / 2.f,
		180.f
	);

	// Start button
	this->startButton.setSize(sf::Vector2f(250.f, 70.f));
	this->startButton.setFillColor(sf::Color(50, 150, 50));
	this->startButton.setPosition(
		this->window->getSize().x / 2.f - 125.f,
		this->window->getSize().y / 2.f + 80.f
	);

	// Start button text
	this->startButtonText.setFont(this->font);
	this->startButtonText.setString("START GAME");
	this->startButtonText.setCharacterSize(30);
	this->startButtonText.setStyle(sf::Text::Bold);
	this->startButtonText.setFillColor(sf::Color::White);

	sf::FloatRect startBounds = this->startButtonText.getLocalBounds();
	this->startButtonText.setOrigin(
		startBounds.left + startBounds.width / 2.f,
		startBounds.top + startBounds.height / 2.f
	);

	this->startButtonText.setPosition(
		this->startButton.getPosition().x + 125.f,
		this->startButton.getPosition().y + 35.f
	);


	// In-game MENU button
	this->menuButton.setSize(sf::Vector2f(70.f, 40.f));
	this->menuButton.setFillColor(sf::Color(50, 150, 50));

	this->menuButton.setPosition(
		this->window->getSize().x - 90.f,
		this->window->getSize().y - 60.f
	);

	// MENU button text
	this->menuButtonText.setFont(this->font);
	this->menuButtonText.setString("MENU");
	this->menuButtonText.setCharacterSize(22);
	this->menuButtonText.setStyle(sf::Text::Bold);
	this->menuButtonText.setFillColor(sf::Color::White);

	sf::FloatRect menuBounds = this->menuButtonText.getLocalBounds();

	this->menuButtonText.setOrigin(
		menuBounds.left + menuBounds.width / 2.f,
		menuBounds.top + menuBounds.height / 2.f
	);

	this->menuButtonText.setPosition(
		this->menuButton.getPosition().x + 35.f,
		this->menuButton.getPosition().y + 20.f
	);

	// PAUSE MENU BACKGROUND
	this->menuBackground.setSize(sf::Vector2f(
		this->window->getSize().x,
		this->window->getSize().y
	));
	this->menuBackground.setFillColor(sf::Color(0, 0, 0, 200));

	// Button dimensions and positions
	float centerX = this->window->getSize().x / 2.f;
	float buttonWidth = 200.f;
	float buttonHeight = 50.f;
	float startY = 180.f;
	float spacing = 65.f;

	// RESUME button
	this->resumeButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	this->resumeButton.setFillColor(sf::Color(50, 150, 50));
	this->resumeButton.setPosition(centerX - buttonWidth / 2.f, startY);

	// INSTRUCTIONS button
	this->instructionsButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	this->instructionsButton.setFillColor(sf::Color(50, 150, 50));
	this->instructionsButton.setPosition(centerX - buttonWidth / 2.f, startY + spacing);

	// ABOUT button
	this->aboutButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	this->aboutButton.setFillColor(sf::Color(50, 150, 50));
	this->aboutButton.setPosition(centerX - buttonWidth / 2.f, startY + spacing * 2);

	// START AGAIN button
	this->startAgainButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	this->startAgainButton.setFillColor(sf::Color(50, 150, 50));
	this->startAgainButton.setPosition(centerX - buttonWidth / 2.f, startY + spacing * 3);

	// RESUME text
	this->resumeText.setFont(this->font);
	this->resumeText.setString("RESUME");
	this->resumeText.setCharacterSize(25);
	this->resumeText.setFillColor(sf::Color::White);

	// INSTRUCTIONS text
	this->instructionsText.setFont(this->font);
	this->instructionsText.setString("INSTRUCTIONS");
	this->instructionsText.setCharacterSize(22);
	this->instructionsText.setFillColor(sf::Color::White);

	// ABOUT text
	this->aboutText.setFont(this->font);
	this->aboutText.setString("ABOUT");
	this->aboutText.setCharacterSize(25);
	this->aboutText.setFillColor(sf::Color::White);

	// START AGAIN text
	this->startAgainText.setFont(this->font);
	this->startAgainText.setString("START AGAIN");
	this->startAgainText.setCharacterSize(25);
	this->startAgainText.setFillColor(sf::Color::White);

	// Center RESUME text
	sf::FloatRect resumeBounds = this->resumeText.getLocalBounds();
	this->resumeText.setOrigin(
		resumeBounds.left + resumeBounds.width / 2.f,
		resumeBounds.top + resumeBounds.height / 2.f
	);
	this->resumeText.setPosition(
		this->resumeButton.getPosition().x + 100.f,
		this->resumeButton.getPosition().y + 25.f
	);

	// Center INSTRUCTIONS text
	sf::FloatRect instructionsBounds = this->instructionsText.getLocalBounds();
	this->instructionsText.setOrigin(
		instructionsBounds.left + instructionsBounds.width / 2.f,
		instructionsBounds.top + instructionsBounds.height / 2.f
	);
	this->instructionsText.setPosition(
		this->instructionsButton.getPosition().x + 100.f,
		this->instructionsButton.getPosition().y + 25.f
	);

	// Center ABOUT text
	sf::FloatRect aboutBounds = this->aboutText.getLocalBounds();
	this->aboutText.setOrigin(
		aboutBounds.left + aboutBounds.width / 2.f,
		aboutBounds.top + aboutBounds.height / 2.f
	);
	this->aboutText.setPosition(
		this->aboutButton.getPosition().x + 100.f,
		this->aboutButton.getPosition().y + 25.f
	);

	// Center START AGAIN text
	sf::FloatRect startAgainBounds = this->startAgainText.getLocalBounds();
	this->startAgainText.setOrigin(
		startAgainBounds.left + startAgainBounds.width / 2.f,
		startAgainBounds.top + startAgainBounds.height / 2.f
	);
	this->startAgainText.setPosition(
		this->startAgainButton.getPosition().x + 100.f,
		this->startAgainButton.getPosition().y + 25.f
	);


	// INSTRUCTIONS TITLE
	this->instructionsTitle.setFont(this->font);
	this->instructionsTitle.setString("HOW TO PLAY");
	this->instructionsTitle.setCharacterSize(35);
	this->instructionsTitle.setFillColor(sf::Color::White);

	sf::FloatRect instructionsTitleBounds = this->instructionsTitle.getLocalBounds();
	this->instructionsTitle.setOrigin(
		instructionsTitleBounds.left + instructionsTitleBounds.width / 2.f,
		instructionsTitleBounds.top + instructionsTitleBounds.height / 2.f
	);

	this->instructionsTitle.setPosition(
		this->window->getSize().x / 2.f,
		160.f
	);

	// INSTRUCTIONS CONTENT
	this->instructionsContent.setFont(this->font);
	this->instructionsContent.setString(
		"A  -  Move Left\n"
		"D  -  Move Right\n"
		"SPACE  -  Shoot"
	);
	this->instructionsContent.setCharacterSize(35);
	this->instructionsContent.setFillColor(sf::Color::White);

	sf::FloatRect contentBounds = this->instructionsContent.getLocalBounds();
	this->instructionsContent.setOrigin(
		contentBounds.left + contentBounds.width / 2.f,
		contentBounds.top + contentBounds.height / 2.f
	);

	this->instructionsContent.setPosition(
		this->window->getSize().x / 2.f,
		280.f
	);

	// BACK BUTTON
	this->backButton.setSize(sf::Vector2f(200.f, 50.f));
	this->backButton.setFillColor(sf::Color(50, 150, 50));
	this->backButton.setPosition(
		this->window->getSize().x / 2.f - 100.f,
		400.f
	);

	// BACK BUTTON TEXT
	this->backButtonText.setFont(this->font);
	this->backButtonText.setString("BACK");
	this->backButtonText.setCharacterSize(25);
	this->backButtonText.setFillColor(sf::Color::White);

	sf::FloatRect backBounds = this->backButtonText.getLocalBounds();
	this->backButtonText.setOrigin(
		backBounds.left + backBounds.width / 2.f,
		backBounds.top + backBounds.height / 2.f
	);

	this->backButtonText.setPosition(
		this->backButton.getPosition().x + 100.f,
		this->backButton.getPosition().y + 25.f
	);
	this->aboutContent.setFont(this->font);
	this->aboutContent.setString(
		"Space Invaders is a classic arcade game.\n"
		"It was released in 1978 by Taito.\n"
		"It was created by Tomohiro Nishikado.\n"
		"This version was developed by Aigerim Turkbaeva\n"
		"The goal is to defend Earth from waves\n"
		"of incoming alien invaders!"
	);
	this->aboutContent.setCharacterSize(29);
	this->aboutContent.setFillColor(sf::Color::White);

	sf::FloatRect aboutContentBounds = this->aboutContent.getLocalBounds();
	this->aboutContent.setOrigin(
		aboutContentBounds.left + aboutContentBounds.width / 2.f,
		aboutContentBounds.top + aboutContentBounds.height / 2.f
	);

	this->aboutContent.setPosition(
		this->window->getSize().x / 2.f,
		290.f
	);

}

//Constructor 
View::View() : powerUpBulletFired(false) {
	std::cout << "Starting initialization..." << std::endl;
	this->initWindow();
	this->showLoadingScreen();
	this->initTextures();
	std::cout << "Textures loaded" << std::endl;
	// Load heart icons for lives display
	if (!this->heartTexture.loadFromFile("Texture/live.png"))
	{
		std::cerr << "ERROR: Could not load live.png for lives!" << std::endl;
	}

	for (int i = 0; i < 5; i++)
	{
		this->heartSprites[i].setTexture(this->heartTexture);
		this->heartSprites[i].setScale(0.5f, 0.5f);
		this->heartSprites[i].setPosition(
			this->window->getSize().x - 150.f + i * 30.f,
			20.f
		);
	}

	this->initGUI();
	std::cout << "GUI loaded" << std::endl;
	this->initPlayer();
	this->initInvaders();
	std::cout << "Invaders loaded" << std::endl;
	
	this->initWorld();
	this->initSystems();
	this->initBackgroundMusic();
	this->initUFO();
	this->initConsole();
	this->initModel();
	
	//Load shoot sound
	if (!this->shootBuffer.loadFromFile("Sound/shoot.wav")) {
		std::cerr << "ERROR::GAME::Failed to load shoot sound" << std::endl;
	}
	this->shootSound.setBuffer(this->shootBuffer);

	// Load explosion sound
	if (!this->explosionBuffer.loadFromFile("Sound/explosion_two.wav")) {
		std::cerr << "ERROR::GAME::Failed to load explosion sound" << std::endl;
	}
	this->explosionSound.setBuffer(this->explosionBuffer);

	// Load player hit sound
	if (!this->playerHitBuffer.loadFromFile("Sound/explosion.wav"))
	{
		std::cerr << "ERROR::GAME::Failed to load player hit sound" << std::endl;
	}

	this->playerHitSound.setBuffer(this->playerHitBuffer);

	// Load invader shooting sound
	if (!this->invaderShootBuffer.loadFromFile("Sound/soundGun.wav"))
	{
		std::cerr << "ERROR::GAME::Failed to load invader shooting sound" << std::endl;
	}
	this->invaderShootSound.setBuffer(this->invaderShootBuffer);

	// Load extra-life bonus sound
	if (!this->extraLifeBuffer.loadFromFile("Sound/bonus1.wav"))
	{
		std::cerr << "Failed to load extra-life sound" << std::endl;
	}
	this->extraLifeSound.setBuffer(this->extraLifeBuffer);

	// Load triple-shot bonus sound
	if (!this->tripleShotBuffer.loadFromFile("Sound/bonus2.wav"))
	{
		std::cerr << "Failed to load triple-shot sound" << std::endl;
	}
	this->tripleShotSound.setBuffer(this->tripleShotBuffer);

	// Load level completion sound
	if (!this->levelCompleteBuffer.loadFromFile("Sound/levelUp.wav"))
	{
		std::cerr << "Failed to load level-up sound" << std::endl;
	}
	this->levelCompleteSound.setBuffer(this->levelCompleteBuffer);

	// Load game over sound
	if (!this->gameOverBuffer.loadFromFile("Sound/gameOver.wav"))
	{
		std::cerr << "Failed to load game over sound" << std::endl;
	}
	this->gameOverSound.setBuffer(this->gameOverBuffer);

	if (!this->ufoHitBuffer.loadFromFile("Sound/ufoDeath.wav"))
	{
		std::cerr << "ERROR::GAME::Failed to load UFO death sound" << std::endl;
	}

	this->ufoHitSound.setBuffer(this->ufoHitBuffer);
	this->ufoHitSound.setVolume(80.f);

	if (!this->invaderMoveBuffer.loadFromFile("Sound/mov.wav"))
	{
		std::cerr << "ERROR: Could not load invader movement sound!" << std::endl;
	}

	this->invaderMoveSound.setBuffer(this->invaderMoveBuffer);
	this->invaderMoveSound.setLoop(true);
	std::cout << "Initialization finished!" << std::endl;
	
}

//Destructor
View::~View() {
    delete this->console;
	delete this->model;
	delete this->ufo;
	delete this->window;
	delete this->player;
	
	//delete invaders
	for (auto& invader : this->invaders) {
		delete invader;	
	}
	//delete Textures
	for (auto& i : this->textures)
	{
		delete i.second;
	}
	//delete Bullets
	for (auto* i : this->bullets)
	{
		delete i;
	}
}

//Functions
void View::run()
{
	while (this->window->isOpen())
	{
		this->updatePollEvents();

		// Pause the game while the menu is open
		if (!this->menuOpen)
		{
			this->updateInput();
			this->updateUFO();
			this->updateBullets();
			this->update();
		}

		this->render();
	}
}

void View::clearGameObjects()
{
	// Delete all invaders
	for (auto* invader : this->invaders)
		delete invader;
	this->invaders.clear();

	// Delete all bullets
	for (auto* bullet : this->bullets)
		delete bullet;
	this->bullets.clear();

	// Delete all shields
	for (auto* shield : this->shields)
		delete shield;
	this->shields.clear();

	// Delete all explosions
	for (auto* explosion : this->explosions)
		delete explosion;
	this->explosions.clear();
}
void View::restartGame()
{
	this->lastScore = this->points;

	// Remove old game objects
	this->clearGameObjects();

	// Reset the existing player (keep the same pointer)
	this->player->reset();

	// Reset level and score
	this->levelManager.reset();
	this->points = 0;
	this->lives = 3;
	this->invaderKillCount = 0;
	this->powerUpBulletFired = false;
	this->gameOver = false;

	// Stop the game-over sound
	this->gameOverSound.stop();

	// Delete the old UFO
	delete this->ufo;
	this->ufo = nullptr;

	// Recreate shields, invaders and UFO
	this->initPlayer();
	this->initLevel();

	// Refresh the displayed information
	this->updateGUI();
}

void View::updatePollEvents()
{
	this->console->updatePollEvents();

	sf::Event event;

	while (this->window->pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			this->window->close();
		}

		if (event.type == sf::Event::KeyPressed &&
			event.key.code == sf::Keyboard::Escape)
		{
			this->window->close();
		}

		// Start Game button
		if (!this->gameStarted &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->startButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->gameStarted = true;
			}
		}

		// Play Again button
		if (this->gameOver &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->playAgainButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->restartGame();
			}
		}

		// Open pause menu
		if (!this->menuOpen &&
			!this->gameOver &&
			this->gameStarted &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->menuButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->menuOpen = true;
			}
		}

		// Resume game
		if (this->menuOpen &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->resumeButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->menuOpen = false;
			}
		}

		// Start Again button
		if (this->menuOpen &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->startAgainButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->restartGame();
				this->menuOpen = false;
			}
		}

		// Open Instructions screen
		if (this->menuOpen &&
			!this->instructionsOpen &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->instructionsButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->instructionsOpen = true;
			}
		}

		// Back from Instructions or About to Pause Menu
		if ((this->instructionsOpen || this->aboutOpen) &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->backButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->instructionsOpen = false;
				this->aboutOpen = false;
			}
		}

		// Open About screen
		if (this->menuOpen &&
			!this->aboutOpen &&
			!this->instructionsOpen &&
			event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

			if (this->aboutButton.getGlobalBounds().contains(
				static_cast<float>(mousePosition.x),
				static_cast<float>(mousePosition.y)))
			{
				this->aboutOpen = true;
			}
		}
	}

	// Change button colors when mouse hovers over them
	sf::Vector2i mousePosition = sf::Mouse::getPosition(*this->window);

	// Start button hover
	if (!this->gameStarted &&
		this->startButton.getGlobalBounds().contains(
			static_cast<float>(mousePosition.x),
			static_cast<float>(mousePosition.y)))
	{
		this->startButton.setFillColor(sf::Color(255, 165, 0));
	}
	else
	{
		this->startButton.setFillColor(sf::Color(50, 150, 50));
	}

	// Play Again button hover
	if (this->gameOver &&
		this->playAgainButton.getGlobalBounds().contains(
			static_cast<float>(mousePosition.x),
			static_cast<float>(mousePosition.y)))
	{
		this->playAgainButton.setFillColor(sf::Color(255, 165, 0));
	}
	else
	{
		this->playAgainButton.setFillColor(sf::Color(50, 150, 50));
	}

	// MENU button hover
	if (this->menuButton.getGlobalBounds().contains(
		static_cast<float>(mousePosition.x),
		static_cast<float>(mousePosition.y)))
	{
		this->menuButton.setFillColor(sf::Color(255, 165, 0));
	}
	else
	{
		this->menuButton.setFillColor(sf::Color(50, 150, 50));
	}
	// RESUME
	this->resumeButton.setFillColor(
		this->menuOpen && !this->instructionsOpen && !this->aboutOpen&&
		this->resumeButton.getGlobalBounds().contains(
			static_cast<float>(mousePosition.x),
			static_cast<float>(mousePosition.y))
		? sf::Color(255, 165, 0) : sf::Color(50, 150, 50)
	);

	// INSTRUCTIONS
	this->instructionsButton.setFillColor(
		this->menuOpen && !this->instructionsOpen && !this->aboutOpen&&
		this->instructionsButton.getGlobalBounds().contains(
			static_cast<float>(mousePosition.x),
			static_cast<float>(mousePosition.y))
		? sf::Color(255, 165, 0) : sf::Color(50, 150, 50)
	);

	// ABOUT
	this->aboutButton.setFillColor(
		this->menuOpen && !this->instructionsOpen && !this->aboutOpen&&
		this->aboutButton.getGlobalBounds().contains(
			static_cast<float>(mousePosition.x),
			static_cast<float>(mousePosition.y))
		? sf::Color(255, 165, 0) : sf::Color(50, 150, 50)
	);

	// START AGAIN
	this->startAgainButton.setFillColor(
		this->menuOpen && !this->instructionsOpen && !this->aboutOpen&&
		this->startAgainButton.getGlobalBounds().contains(
			static_cast<float>(mousePosition.x),
			static_cast<float>(mousePosition.y))
		? sf::Color(255, 165, 0) : sf::Color(50, 150, 50)
	);

	// BACK
	this->backButton.setFillColor(
		(this->instructionsOpen || this->aboutOpen) &&
		this->backButton.getGlobalBounds().contains(
			static_cast<float>(mousePosition.x),
			static_cast<float>(mousePosition.y))
		? sf::Color(255, 165, 0) : sf::Color(50, 150, 50)
	);

}

void View::updateInvaderShooting() {
	
	for (auto* invader : this->invaders) {
		if (invader->canShoot()) {
			// Create a new bullet for the invader
			Bullet* invaderBullet = new Bullet(
				this->textures["INVADER_BULLET"],
				invader->getPosition().x + invader->getBounds().width / 2.f, // Centered horizontally
				invader->getPosition().y + invader->getBounds().height, // Just below the invader
				0.f, 1.f, 5.f, BulletType::INVADER  // Bullet direction: downwards
			);
			this->bullets.push_back(invaderBullet);

			// Play invader shooting sound
			this->invaderShootSound.play();

			// Reset the shoot timer for the invader
			invader->resetShootTimer();
		}
	}
	}


void View::updateUFO() {

	this->model->updateUFO();
}

void View::updateWorld()
{
}

void View::updateCollision()
{

	// Player Boundary Collision

	sf::FloatRect playerBounds = this->player->getBounds();

	// Left collision
	if (playerBounds.left < 0.f)
	{
		this->player->setPosition(
			0.f,
			playerBounds.top
		);
	}

	// Right collision
	else if (playerBounds.left + playerBounds.width > this->window->getSize().x)
	{
		this->player->setPosition(
			this->window->getSize().x - playerBounds.width,
			playerBounds.top
		);
	}

	// Top collision
	if (playerBounds.top < 0.f)
	{
		this->player->setPosition(
			this->player->getBounds().left,
			0.f
		);
	}

	// UFO collision with player bullets
	for (auto* bullet : this->bullets) {
		if (this->ufo && this->ufo->getBounds().intersects(bullet->getBounds())) {
			this->ufo->kill();  // Kill the UFO
			this->ufoHitSound.play();



			// Remove the bullet from the vector and delete it
			delete bullet;
			this->bullets.erase(std::remove(this->bullets.begin(), this->bullets.end(), bullet), this->bullets.end());

			break;  // UFO hit, no need to check other bullets
		}
	}
	// Shield collision with bullets
	for (size_t i = 0; i < this->bullets.size(); )
	{
		Bullet* bullet = this->bullets[i];

		// Ignore power-up bullets
		if (bullet->getType() == BulletType::POWER_UP ||
			bullet->getType() == BulletType::POWER_UP_BULLET)
		{
			++i;
			continue;
		}

		bool bulletHitShield = false;

		for (size_t j = 0; j < this->shields.size(); ++j)
		{
			Shield* shield = this->shields[j];

			if (bullet->getBounds().intersects(shield->getBounds()))
			{
				shield->takeDamage(1);
				bulletHitShield = true;

				// Remove destroyed shield
				if (shield->isDestroyed())
				{
					delete shield;
					this->shields.erase(this->shields.begin() + j);
				}

				break;
			}
		}

		if (bulletHitShield)
		{
			delete bullet;
			this->bullets.erase(this->bullets.begin() + i);
		}
		else
		{
			++i;
		}
	}
}

void View::updateInput()
{
	this->console->updateInput();
}


void View::addBullet(Bullet* bullet) {
	this->bullets.push_back(bullet);
}

void View::updateGUI()
{
	std::stringstream ss;
	ss << "Points: " << this->points;
	this->pointText.setString(ss.str());

	

	// Update level text
	ss.str(""); // Clear the stringstream
	ss << "Level: " << levelManager.getCurrentLevel(); // Assuming you have a levelManager object
	this->levelText.setString(ss.str());
}

void View::playGameOverSound()
{
	if (!this->gameOver)
	{
		this->gameOver = true;

		this->currentScoreText.setString(
			"Your current score: " + std::to_string(this->points)
		);

		this->lastScoreText.setString(
			"Your last score: " + std::to_string(this->lastScore)
		);

		// Center current score
		sf::FloatRect currentBounds = this->currentScoreText.getLocalBounds();
		this->currentScoreText.setOrigin(
			currentBounds.left + currentBounds.width / 2.f,
			currentBounds.top + currentBounds.height / 2.f
		);
		this->currentScoreText.setPosition(
			this->window->getSize().x / 2.f, 230.f
		);

		// Center last score
		sf::FloatRect lastBounds = this->lastScoreText.getLocalBounds();
		this->lastScoreText.setOrigin(
			lastBounds.left + lastBounds.width / 2.f,
			lastBounds.top + lastBounds.height / 2.f
		);
		this->lastScoreText.setPosition(
			this->window->getSize().x / 2.f, 290.f
		);
		this->invaderShootSound.stop();
		this->gameOverSound.play();
	}
}


void View::renderGUI()
{
	this->window->draw(this->pointText);
	this->window->draw(this->levelText);
}

//background
void View::renderWorld()
{
	this->window->draw(this->worldBackground);
}


void View::update()
{
	if (!this->gameStarted)
	{
		return;
	}

	if (this->ufo->isAlive()) {
		this->ufo->update();
	}

	if (this->player->getAliveStatus()) {
		this->player->update();
		this->updateCollision();
		this->model->updateBullets();
		this->updateEnemiesAndFight();
	}
	else {
		this->playGameOverSound();
	}

	this->updateWorld();
	this->updateGUI();
	if (!this->gameOver && this->gameStarted &&
		this->player->getAliveStatus())
	{
		this->updateInvaderShooting();
	}
	this->model->updateUFO();
	this->checkLevelCompletion();

	// Update invaders
	for (auto* invader : this->invaders) {
		invader->update();
	}

	// Play invader movement sound
	if (!this->gameOver && this->gameStarted &&
		!this->menuOpen && !this->invaders.empty())
	{
		if (this->invaderMoveSound.getStatus() != sf::Sound::Playing)
		{
			this->invaderMoveSound.play();
		}
	}
	else
	{
		this->invaderMoveSound.stop();
	}

	// Update shields
	for (auto* shield : this->shields) {
		shield->update();
	}

	// Update explosions
	for (size_t i = 0; i < explosions.size(); ++i) {
		explosions[i]->update();

		if (explosions[i]->isFinished()) {
			delete explosions[i];
			explosions.erase(explosions.begin() + i);
			--i;
		}
	}
}

void View::updateBullets(){

	this->model->updateBullets();
}


void View::updateInvadersSpeed() {
	float currentSpeed = levelManager.getInvaderSpeed();
	for (auto& invader : invaders) {  // invaders ist eine Sammlung von Zeigern
		invader->updateSpeed(currentSpeed);  // Verwende den Pfeiloperator, um auf die Methode zuzugreifen
	}
}

void View::nextLevel() {
	levelManager.nextLevel();
	this->levelCompleteSound.play();
	updateInvadersSpeed();
	int currentLevel = levelManager.getCurrentLevel();
	for (auto& invader : invaders) {
		invader->setShootIntervalBasedOnLevel(currentLevel);
	}
}

void View::updateEnemiesAndFight() {

	bool playerHit = false; // Flag to indicate if player is hit
	bool gameOverByBottom = false; // Flag to indicate game over by bottom

	for (std::vector<Invaders*>::size_type i = 0;  i < this->invaders.size(); ++i)
	{
		this->invaders[i]->update();

		//new
		// Check if any invader reaches the player
		if (this->invaders[i]->getBounds().intersects(this->player->getBounds()))
		{
			playerHit = true; // Player is hit
			break; // Exit the loop
		}

		// Check if any invader reaches the bottom of the window
		if (this->invaders[i]->getBounds().top + this->invaders[i]->getBounds().height >= this->window->getSize().y)
		{
			gameOverByBottom = true;
			break; // Exit the loop
		}

		for (size_t k = 0; k < this->bullets.size(); k++)
		{
			if (this->bullets[k]->getType() == BulletType::PLAYER &&
				this->bullets[k]->getBounds().intersects(this->invaders[i]->getBounds()))
			{
				// Create explosion
				explosions.push_back(new Explosion(this->textures["EXPLOSION"], this->invaders[i]->getPosition()));
				// Play explosion sound
				this->explosionSound.play();
				//points
				this->points += this->invaders[i]->getPoints();
				//delete bullet
				delete this->bullets[k];
				this->bullets.erase(this->bullets.begin() + k);
				delete this->invaders[i];
				this->invaders.erase(this->invaders.begin() + i);
				// Since we deleted an invader, adjust the index i

				////////
				// Increment invader kill count
				this->invaderKillCount++;

				// Check if power-up bullet should be fired
				if (!this->powerUpBulletFired && (this->invaderKillCount == this->totalInvaders / 2 || this->invaderKillCount == 10))
				{
					this->powerUpBulletFired = true;
					// Create the power-up bullet
					Bullet* powerUpBullet = new Bullet(
						this->textures["POWER_UP_BULLET"], // Use a texture for the power-up bullet
						this->ufo->getPosition().x + this->ufo->getBounds().width / 2.f, // Centered horizontally
						this->ufo->getPosition().y + this->ufo->getBounds().height, // Just below the UFO
						0.f, 1.f, 1.f, BulletType::POWER_UP_BULLET  // Bullet direction: downwards, slower speed
					);

					// Add the power-up bullet to your bullets vector
					this->bullets.push_back(powerUpBullet);
				}
				--i;
				break; // Exit the bullet loop, as this invader is already destroyed
			}
		}
	}

	// Check if player is hit
	if (playerHit)
	{
		this->player->takeDamage();
		if (!this->player->getAliveStatus())
		{
			this->playGameOverSound();
		}
	}

	// Check if game over by bottom
	if (gameOverByBottom)
	{
		this->playGameOverSound();
	}
	// Handle player being hit by invader bullets
	for (std::vector<Bullet*>::size_type k = 0; k < this->bullets.size(); ++k)
	{
		// Check if the bullet is an invader bullet
		if (this->bullets[k]->getType() == BulletType::INVADER &&
			this->bullets[k]->getBounds().intersects(this->player->getBounds()))
		{
			// Handle player hit
			this->player->takeDamage();
			this->playerHitSound.play();

			// Handle player hit (e.g., decrease life, end game, etc.)
			delete this->bullets[k];
			this->bullets.erase(this->bullets.begin() + k);
			break; // Exit loop as player is hit
		}
	}
	// Handle player being hit by UFO bullets
	for (std::vector<Bullet*>::size_type j = 0; j < this->bullets.size(); ++j) {
		// Check if the bullet is a UFO bullet
		if (this->bullets[j]->getType() == BulletType::UFO &&
			this->bullets[j]->getBounds().intersects(this->player->getBounds())) {

			// Handle player hit
			this->player->takeDamage();
			this->playerHitSound.play();

			// Remove the bullet
			delete this->bullets[j];
			this->bullets.erase(this->bullets.begin() + j);

			// Check if the player is dead
			if (!this->player->getAliveStatus()) {
				this->playGameOverSound();// Set game over if player is dead
				break; // Exit loop as player is hit
			}

			// Adjust index after erasing
			j--;
		}
	}

	// Handle player being hit by power-up bullets
	for (std::vector<Bullet*>::size_type j = 0; j < this->bullets.size(); ++j) {
		if (this->bullets[j]->getType() == BulletType::POWER_UP &&
			this->bullets[j]->getBounds().intersects(this->player->getBounds())) {

			// Increase player's life
			this->player->addHealth();
			this->extraLifeSound.play();

			// Remove the power-up bullet
			delete this->bullets[j];
			this->bullets.erase(this->bullets.begin() + j);

			j--; // Adjust index after erasing
		}
	}

	// Handle player being hit by triple-power-up bullets
	for (std::vector<Bullet*>::size_type j = 0; j < this->bullets.size(); ++j) {
		if (this->bullets[j]->getType() == BulletType::POWER_UP_BULLET &&
			this->bullets[j]->getBounds().intersects(this->player->getBounds())) {

			// Increase player's life
			//this->player->addHealth();
			this->player->setPowerUpActive(true);
			this->tripleShotSound.play();

			// Remove the power-up bullet
			delete this->bullets[j];
			this->bullets.erase(this->bullets.begin() + j);

			j--; // Adjust index after erasing
		}
	}
}

void View::render()
{
	this->window->clear();

	// Show start screen before the game begins
	if (!this->gameStarted)
	{
		this->window->clear(sf::Color::Black);

		this->window->draw(this->titleText);
		this->window->draw(this->startButton);
		this->window->draw(this->startButtonText);

		this->window->display();
		return;
	}

	// Draw world background
	this->renderWorld();

	// Draw UFO
	this->ufo->render(*this->window);

	// Draw player
	this->player->render(*this->window);

	// Draw bullets
	for (auto* bullet : this->bullets)
	{
		bullet->render(this->window);
	}

	// Draw invaders
	for (auto* invader : this->invaders)
	{
		invader->renderTo(*this->window);
	}

	// Draw explosions
	for (auto* explosion : explosions)
	{
		explosion->render(*this->window);
	}

	// Draw shields
	for (auto* shield : this->shields)
	{
		shield->render(*this->window);
	}

	// Draw GUI
	this->renderGUI();

	this->window->draw(this->menuButton);
	this->window->draw(this->menuButtonText);
	// Draw hearts
	for (int i = 0; i < this->player->getHealth() && i < 5; i++)
	{
		this->window->draw(this->heartSprites[i]);
	}

	// Draw pause menu on top of the game
	if (this->menuOpen)
	{
		this->window->draw(this->menuBackground);

		if (this->instructionsOpen)
		{
			// Instructions screen
			this->window->draw(this->instructionsTitle);
			this->window->draw(this->instructionsContent);
			this->window->draw(this->backButton);
			this->window->draw(this->backButtonText);
		}
		else if (this->aboutOpen)
		{
			// About screen
			this->window->draw(this->aboutTitle);
			this->window->draw(this->aboutContent);
			this->window->draw(this->backButton);
			this->window->draw(this->backButtonText);
		}
		else
		{
			// Pause menu
			this->window->draw(this->resumeButton);
			this->window->draw(this->resumeText);

			this->window->draw(this->instructionsButton);
			this->window->draw(this->instructionsText);

			this->window->draw(this->aboutButton);
			this->window->draw(this->aboutText);

			this->window->draw(this->startAgainButton);
			this->window->draw(this->startAgainText);
		}
	}

	// Draw Game Over screen last, so it appears above everything
	if (this->gameOver)
	{
		this->window->draw(this->gameOverBackground);
		this->window->draw(this->gameOverText);

		this->window->draw(this->currentScoreText);
		this->window->draw(this->lastScoreText);

		this->window->draw(this->playAgainButton);
		this->window->draw(this->playAgainText);
	}

	this->window->display();
}