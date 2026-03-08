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
    m_pacmanHero.reset();
    for (auto& Enemy : m_enemies)
    {
        Enemy.reset();
    }
    m_enemies.clear();
    m_wallPositions.clear();
    m_foodPositions.clear();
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

    g_gameInstance = this;

    glfwSetKeyCallback(window,
        [](GLFWwindow* w, int key, int scancode, int action, int mods)
        {
            if (action == GLFW_PRESS)
            {
                switch (key)
                {
                    case GLFW_KEY_UP: g_gameInstance->m_pacmanChoosedDir = EDirection::Up; break;
                    case GLFW_KEY_W: g_gameInstance->m_pacmanChoosedDir = EDirection::Up; break;
                    case GLFW_KEY_DOWN: g_gameInstance->m_pacmanChoosedDir = EDirection::Down; break;
                    case GLFW_KEY_S: g_gameInstance->m_pacmanChoosedDir = EDirection::Down; break;
                    case GLFW_KEY_LEFT: g_gameInstance->m_pacmanChoosedDir = EDirection::Left; break;
                    case GLFW_KEY_A: g_gameInstance->m_pacmanChoosedDir = EDirection::Left; break;
                    case GLFW_KEY_RIGHT: g_gameInstance->m_pacmanChoosedDir = EDirection::Right; break;
                    case GLFW_KEY_D: g_gameInstance->m_pacmanChoosedDir = EDirection::Right; break;
                    case GLFW_KEY_R:
                        if (g_gameInstance->m_gameOver) g_gameInstance->restartGame();
                        break;
                    case GLFW_KEY_ENTER:
                    {
                        if (!g_gameInstance->m_gameStarted)
                        {
                            g_gameInstance->restartGame();
                        }
                        break;
                    }
                    default: break;
                }
            }
        });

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
    m_pacmanChoosedDir = EDirection::None;
    m_gameStarted = true;
    m_gameOver = false;
    m_playerSpeed = m_gameSettings.c_playerSpeed;
    m_aiSpeed = m_gameSettings.c_enemySpeed;
    m_win = false;
    loadLevel();
    spawnHero();
    spawnEnemies();
}

void PacmanGame::loadLevel()
{
    std::istringstream stream(m_gameSettings.c_level);
    std::string line;
    int y = -1;  // y = 0 for text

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
                default: break;
            }
        }
        y++;
    }

    m_pacmanRender->setWalls(m_wallPositions);
}

void PacmanGame::spawnHero()
{
    m_pacmanHero.reset();
    m_pacmanHero = std::make_unique<Hero>(Vec2i(22, 11));
}

void DustPacman::PacmanGame::spawnEnemies()
{
    // clearing
    for (auto& Enemy : m_enemies)
    {
        Enemy.reset();
    }
    m_enemies.clear();

    auto m_redGhost = std::make_unique<Hero>(Vec2i(1, 2));
    auto m_cianGhost = std::make_unique<Hero>(Vec2i(21, 2));
    auto m_orangeGhost = std::make_unique<Hero>(Vec2i(1, 21));
    m_enemies.push_back(std::move(m_redGhost));
    m_enemies.push_back(std::move(m_cianGhost));
    m_enemies.push_back(std::move(m_orangeGhost));
}

void PacmanGame::updateGame(const float& deltaTime)
{
    if (!m_gameStarted || m_gameOver) return;

    m_timeSinceLastUpdate += deltaTime;
    m_timeSinceLastAIUpdate += deltaTime;
    if (m_timeSinceLastAIUpdate >= m_aiSpeed)
    {
        m_timeSinceLastAIUpdate = 0.f;
        moveAI();
    }

    if (m_timeSinceLastUpdate < m_playerSpeed) return;

    // gametick
    m_timeSinceLastUpdate = 0.f;

    // walls
    Vec2i hypPos = m_pacmanHero->checkNewPosition(m_pacmanChoosedDir);
    bool wallHit = false;
    for (const auto wall : m_wallPositions)
    {
        if (hypPos == wall)
        {
            wallHit = true;
            break;
        }
    }
    wallHit ? m_pacmanHero->changePosition(EDirection::None) : m_pacmanHero->changePosition(m_pacmanChoosedDir);
    m_pacmanChoosedDir = EDirection::None;

    const Vec2i herPos = m_pacmanHero->getHeroPosition();
    checkEnemyCollisionWithHero();

    // food
    for (auto it = m_foodPositions.begin(); it != m_foodPositions.end(); ++it)
    {
        if (*it == herPos)
        {
            m_foodPositions.erase(it);
            if (m_foodPositions.size() == 0)
            {
                m_gameOver = true;
                m_win = true;
                return;
            }
            break;
        }
    }
}

std::vector<Vec2i> DustPacman::PacmanGame::enemyLocations() const
{
    std::vector<Vec2i> locations{};
    for (int i = 0; i < m_enemies.size(); i++)
    {
        locations.push_back(m_enemies[i]->getHeroPosition());
    }
    return locations;
}

void DustPacman::PacmanGame::moveAI()
{
    for (int i = 0; i < m_enemies.size(); i++)
    {
        EDirection lastDir = m_enemies[i]->getLastDir();
        std::vector<EDirection> availableDirs;
        EDirection oppositeDir = getOppositeDir(lastDir);

        for (int d = 1; d <= 4; d++)
        {
            EDirection dir = static_cast<EDirection>(d);
            Vec2i hypPos = m_enemies[i]->checkNewPosition(dir);

            // wall collision check
            bool isWall = false;
            for (const auto& wall : m_wallPositions)
            {
                if (hypPos == wall)
                {
                    isWall = true;
                    break;
                }
            }

            if (!isWall)
            {
                availableDirs.push_back(dir);
            }
        }

        if (availableDirs.empty())
        {
            m_enemies[i]->changePosition(EDirection::None);
            continue;
        }

        if (availableDirs.size() == 1)
        {
            m_enemies[i]->changePosition(availableDirs[0]);
            continue;
        }

        std::vector<EDirection> goodDirs;
        for (const auto& dir : availableDirs)
        {
            if (dir != oppositeDir)
            {
                goodDirs.push_back(dir);
            }
        }

        if (!goodDirs.empty())
        {
            int randomIndex = rand() % goodDirs.size();
            m_enemies[i]->changePosition(goodDirs[randomIndex]);
        }
        else
        {
            m_enemies[i]->changePosition(oppositeDir);
        }
    }

    checkEnemyCollisionWithHero();
}

EDirection DustPacman::PacmanGame::randDir(const std::vector<EDirection>& excludeDirs) const
{
    EDirection result;
    bool success{false};
    int random{0};
    while (!success)
    {
        result = static_cast<EDirection>(rand() % 4 + 1);  // 1-4
        success = true;
        for (const auto& dir : excludeDirs)
        {
            if (dir == result)
            {
                success = false;
                break;
            }
        }
    }

    return result;
}

EDirection DustPacman::PacmanGame::getOppositeDir(EDirection dir) const
{
    switch (dir)
    {
        case EDirection::Left: return EDirection::Right;
        case EDirection::Right: return EDirection::Left;
        case EDirection::Up: return EDirection::Down;
        case EDirection::Down: return EDirection::Up;
        default: return EDirection::None;
    }
}

void DustPacman::PacmanGame::checkEnemyCollisionWithHero()
{
    const Vec2i herPos = m_pacmanHero->getHeroPosition();
    for (const auto enPos : enemyLocations())
    {
        if (herPos == enPos)
        {
            m_gameOver = true;
            return;
        }
    }
}

void PacmanGame::renderGame()
{
    if (m_gameStarted)
    {
        m_pacmanRender->renderAll(m_gameStarted, m_gameOver, m_win, &m_foodPositions, m_pacmanHero->getHeroPosition(), enemyLocations());
    }
    else
    {
        m_pacmanRender->renderAll(m_gameStarted, m_gameOver, m_win, nullptr, Vec2i{-5, -5}, std::vector<Vec2i>{});
    }
}
