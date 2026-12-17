# Space Invaders

A recreation of the classic **Space Invaders (1978)** arcade game, developed in C++ using SFML as a university project.

## About the Project

This project is a C++ implementation inspired by the original Space Invaders arcade game. It was developed as a university project to practice object-oriented programming, game development and software design principles.

The project uses the SFML multimedia library for graphics, audio and input handling. Its initial development was supported by SFML learning tutorials, and the game was extended with additional gameplay mechanics, visual elements, sound effects and user interface features.

ChatGPT was used as a programming assistant for implementation support and debugging.

## Features

- Player movement and shooting
- Multiple animated enemy types
- Progressive difficulty and level management
- UFO enemies and bonus rewards
- Damageable shields
- Extra-life and triple-shot power-ups
- Background music and sound effects
- Start screen and pause menu
- Instructions and About screens
- Game Over screen with score tracking
- Restart functionality

## Screenshots

### Start Screen
![Start Screen](SFMLExample/screenshots/space01.jpg)

### Gameplay
![Start Screen](SFMLExample/screenshots/space02.jpg)

### Pause Menu
![Start Screen](SFMLExample/screenshots/space03.jpg)

### Game Over
![Start Screen](SFMLExample/screenshots/space04.jpg)

## Controls

| Key | Action |
|---|---|
| A | Move left |
| D | Move right |
| Space | Shoot |

## Technologies

- **Language:** C++
- **Graphics and Audio:** SFML 2.4.2
- **IDE:** Microsoft Visual Studio
- **Platform:** Windows

## Project Architecture – MVC

The project follows the **Model-View-Controller (MVC)** design pattern.

### Model

The Model contains the core game objects and game logic, including:

- Player
- Invaders
- UFO
- Bullet
- Shield
- Power-ups

It manages game state and the interactions between game objects.

### View

The View is responsible for displaying the game and updating the visual representation of the game state.

SFML is used for rendering graphics, playing sounds and displaying the game interface.

### Controller

The Controller handles user input and translates it into commands.

It supports keyboard controls and separates input handling from the main game logic.

## Installation and Running

### Requirements

- Windows
- Microsoft Visual Studio
- SFML 2.4.2 (Visual C++ 14, 32-bit)

### Setup

1. Download and install [SFML 2.4.2](https://www.sfml-dev.org/download/sfml/2.4.2/).
2. Open the project solution in Visual Studio.
3. Configure the SFML include and library directories.
4. Make sure the project platform is set to **Win32 (x86)**.
5. Build the solution.
6. Run the application.

Make sure the required SFML DLL files and game resource folders (`Texture`, `Sound` and `Fonts`) are available when running the game.

## Credits and Acknowledgements

- **Suraj Sharma – FourKnob:** SFML learning tutorials and initial guidance. [YouTube channel](https://www.youtube.com/@SurajSharmaFourKnob) | [Learn C++ SFML playlist](https://www.youtube.com/watch?v=yEiZalvDOj4&list=PL6xSOsbVA1eaJnHo_O6uB4qU8LZWzzKdo)
- **ChatGPT (OpenAI):** Programming assistance and debugging.
