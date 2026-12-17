#include "LevelManager.h"

LevelManager::LevelManager()
    : currentLevel(1), invaderSpeed(0.7f), levelProgress(0.0f) {}
//updating the invader speed for the new level
void LevelManager::nextLevel() {
    ++currentLevel;
    levelProgress = 0.0f; // Reset level progress for the new level
    updateInvaderSpeed();
}

// Returns the current level number.
int LevelManager::getCurrentLevel() const {
    return currentLevel;
}

// Returns the current speed of the invaders.
float LevelManager::getInvaderSpeed() const {
    return invaderSpeed;
}
// Updates the speed of the invaders based on the current level
void LevelManager::updateInvaderSpeed() {
    
    float baseSpeed = 0.7f + (currentLevel - 1) * 0.07f; //change this number if faster

   
    invaderSpeed = baseSpeed + levelProgress * (0.07f * currentLevel);

    // maximum speed 
    float maxSpeed = 2.5f; 
    if (invaderSpeed > maxSpeed) {
        invaderSpeed = maxSpeed;
    }
}

void LevelManager::updateLevelProgress(float deltaTime) {
    // Increase level progress gradually based on time passed
    levelProgress += deltaTime * 0.04f; // Adjust the factor to control speed increase rate

    // Clamp levelProgress to 1.0f to prevent it from going beyond the level's max speed
    if (levelProgress > 1.0f) {
        levelProgress = 1.0f;
    }

    // Update the speed with the new level progress
    updateInvaderSpeed();
}

void LevelManager::reset()
{
    currentLevel = 1;
    invaderSpeed = 0.7f;
    levelProgress = 0.0f;
}
