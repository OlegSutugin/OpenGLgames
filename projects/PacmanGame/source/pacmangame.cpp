#include "pacmangame.h"
#include <iostream>
#include "render.h"
#include "hero.h"
#include <chrono>
#include <vector>
#include <GL/glew.h>
#include <glfw/glfw3.h>

using namespace DustPacman;

static PacmanGame* g_gameInstance = nullptr;

PacmanGame::PacmanGame()
{
    m_pacmanRender = std::make_unique<Render>();
    initGame();
}

PacmanGame::~PacmanGame() 
{
    m_pacmanRender.reset();
}

void PacmanGame::initGame() 
{
    WindowSettings windowSettings{"PacmanGame"};
    GameSettings gameSettings;
    const bool windowInitialized = m_pacmanRender->InitWindow(windowSettings, gameSettings);
    if (!windowInitialized)
    {
        m_pacmanRender.reset();
        return;
    }

    auto window = m_pacmanRender->GetWindow();
    if (!window) return;

    loadLevel();
    auto lastTime = std::chrono::high_resolution_clock::now();
    while (!glfwWindowShouldClose(window))
    {
        auto currentTime = std::chrono::high_resolution_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        glfwPollEvents();

        updateGame(deltaTime);

        renderGame();
    }

}

void DustPacman::PacmanGame::restartGame() 
{
    m_wallPositions.clear();
    m_foodPositions.clear();
    loadLevel();
}

void PacmanGame::loadLevel() 
{
    std::istringstream stream(m_gameSettings.c_level);
    std::string line;
    int y = -1; //y = 0 for text

    while (std::getline(stream, line))
    {
        for (int x = 0; x < line.length(); x++)
        {
            const char c = line[x];
            switch (c)
            {
                case '*':  // wall
                    m_wallPositions.push_back(Vec2i(x, y));
                    break;
                case ' ':  // food
                    m_foodPositions.push_back(Vec2i(x, y));
                    break;
                    //TODO::  ghosts, player
            }
        }
        y++;
    }
    m_pacmanRender->setWalls(m_wallPositions);
}

void PacmanGame::updateGame(const float& deltaTime) {}

void PacmanGame::renderGame() 
{
    m_pacmanRender->renderAll(&m_foodPositions);
}
