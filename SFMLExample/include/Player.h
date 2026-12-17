#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
//#include <SFML/Audio.hpp> 
#include<iostream>
class Player
{
private:
	//int lives;
	sf::Sprite sprite;
	sf::Texture texture;

	float movementSpeed;
    float attackCooldownMax;
	float attackCooldown;
	int health;
	bool isAlive;
    bool powerUpActive;
	
	
	sf::Clock powerUpClock;
	float powerUpDuration;

	//player explodes if he loses 3 lives
	sf::Texture explosionTexture;

	//Private Functions
	void initTexture();
	void initVariables();
	void initSprite();



public:
	Player();
	virtual ~Player();

	//Accessor
	const sf::Vector2f& getPos() const;
	const sf::FloatRect getBounds() const;
	int getHealth() const;

	//Functions
	void move(const float dirX, const float dirY);

	// Method to get current attack cooldown
    float getAttackCooldown() const;

	bool getAliveStatus() const;
	void takeDamage();
	void addHealth(); 
	//rse
	void reset();
	//check if the power-up is active
	bool isPowerUpActive() const;
	sf::Vector2f getPosition() const;

	//Modifier
    void setPowerUpActive(bool active);
	void setPosition(const sf::Vector2f pos);
	void setPosition(const float x, const float y);

	const bool canAttack();
	void updateAttack();
	void update();
	void render(sf::RenderTarget& target);

};

