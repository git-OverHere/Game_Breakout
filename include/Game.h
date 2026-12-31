#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <vector>

#include "Engine/GameLevel.h"
#include "Engine/PowerUp.h"

enum GameState {
    GAME_ACTIVE,
    GAME_MENU,
    GAME_WIN
};

enum Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

// Game holds all game-related state and functionality.
// Combines all game-related data into a single class for
// easy access to each of the components and manageability.
class Game
{
    public:
        // game state
        GameState State;
        bool Keys[1024];
        bool KeysProcessed[1024];
        unsigned int Width, Height;
        // level state
        std::vector<Engine::GameLevel> Levels;
        unsigned int Level;
        unsigned int Lives;
        // powerups
        std::vector<Engine::PowerUp> PowerUps;

        // constructor/deconstructor
        Game(unsigned int width, unsigned int height);
        ~Game();
        // initialize game state (load all shaders/textures/levels)
        void Init();
        // game loop
        void ProcessInput(float dt);
        void Update(float dt);
        void Render();
        void DoCollisions();
        // reset on ball out of bounds
        void ResetLevel();
        void ResetPlayer();
        // Powerup spawner
        void SpawnPowerUps(Engine::GameObject &block);
        void UpdatePowerUps(float dt);
};