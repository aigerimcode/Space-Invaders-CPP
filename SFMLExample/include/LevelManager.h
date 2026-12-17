#pragma once
#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H

class Game;

class LevelManager {
public:
    LevelManager();
    void nextLevel();
    int getCurrentLevel() const;
    float getInvaderSpeed() const;
    void updateLevelProgress(float deltaTime);
    void reset();
private:
    int currentLevel;
    float invaderSpeed;
    float levelProgress;
    void updateInvaderSpeed();
};

#endif // LEVELMANAGER_H
