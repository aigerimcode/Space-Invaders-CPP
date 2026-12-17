#pragma once
#ifndef INVADERS_H
#define INVADERS_H

#include<SFML/Graphics.hpp>
#include "Player.h"
#include<iostream>
#include <vector>
#include <map>
#include <string>


class Bullet;

enum class InvaderType {
	RED,
	YELLOW,
	BLUE
};

class Invaders
{

public:
	Invaders(InvaderType type);

	~Invaders();

	void renderTo(sf::RenderWindow& window);
	void setInvaderPos(sf::Vector2f newPos);
	void moveTo(sf::Vector2f distance);
	void move(sf::Vector2f distance);
	void update();

	void update(float deltaTime);
	void setLevel(int level);

	bool canShoot();
	void resetShootTimer();
	void updateSpeed(float newSpeed);
	
	 // Accessor for texture (for testing only)
    const sf::Texture& getTexture() const;
    // Accessor for shooting interval (for testing only)
    sf::Time getShootingInterval() const;
	

	void setSpeed(float speed);
	void setShootingInterval(sf::Time interval);
	void setShootIntervalBasedOnLevel(int level);
	//Accessor
	const sf::FloatRect getBounds() const;
	const int& getPoints() const;
	sf::FloatRect getGlobalBounds() const;

	//invaderExplosion method
	sf::Vector2f getPosition() const;

	//speedup
	Invaders() : direction(1) {}
	void updateMovement() {
		
	}

private:
	const sf::Texture* texture = nullptr;
	const sf::Texture* texture2 = nullptr;
	sf::Sprite invader;

	bool movingDown = false;
	float dropDistance = 0.f;
	int previousDirection = 1;

	// Animation
	sf::Clock animationClock;
	bool animationFrame = false;
	void updateAnimation();

	void loadTexture();
	
	

	
	
 InvaderType type;	
    float x;
    float y;
    float speed;
    float direction;
    int points;
	// Movement related variables
	
	

	sf::Clock shootTimer;
	sf::Time shootInterval;

	static const float ENEMY_MOVE_SPEED;
	static const float SCREEN_WIDTH;
	static const float BASE_SIZE;
	static const float SCREEN_HEIGHT;

};


#endif // !INVADERS_H 