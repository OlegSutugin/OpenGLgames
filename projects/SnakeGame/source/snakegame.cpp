#include "snakegame.h"
#include <iostream>
#include "render.h"
#include "snake.h"
#include <chrono>
#include <vector>
#include <GL/glew.h>
#include <glfw/glfw3.h>

using namespace DustSnake;

static SnakeGame* g_gameInstance = nullptr;

SnakeGame::SnakeGame()
{
    m_snakeRender = std::make_unique<Render>();
    startGame();
}

SnakeGame::~SnakeGame() {}

void SnakeGame::startGame()
{
    GameSettings gameSettings;
    m_gameSpeed = gameSettings.c_playerSpeed;
    m_gameSpeedAtStart = gameSettings.c_playerSpeed;

    WindowSettings settings{"SnakeGame"};
    const bool windowInitialized = m_snakeRender->InitWindow(settings);
    if (!windowInitialized)
    {
        m_snakeRender.reset();
        return;
    }

    auto window = m_snakeRender->GetWindow();
    g_gameInstance = this;

    glfwSetKeyCallback(window,
        [](GLFWwindow* w, int key, int scancode, int action, int mods)
        {
            if (action == GLFW_PRESS)
            {
                switch (key)
                {
                    case GLFW_KEY_UP:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Down) g_gameInstance->m_snakeChoosedDir = EDirection::Up;
                        break;
                    case GLFW_KEY_W:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Down) g_gameInstance->m_snakeChoosedDir = EDirection::Up;
                        break;
                    case GLFW_KEY_DOWN:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Up) g_gameInstance->m_snakeChoosedDir = EDirection::Down;
                        break;
                    case GLFW_KEY_S:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Up) g_gameInstance->m_snakeChoosedDir = EDirection::Down;
                        break;
                    case GLFW_KEY_LEFT:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Right) g_gameInstance->m_snakeChoosedDir = EDirection::Left;
                        break;
                    case GLFW_KEY_A:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Right) g_gameInstance->m_snakeChoosedDir = EDirection::Left;
                        break;
                    case GLFW_KEY_RIGHT:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Left) g_gameInstance->m_snakeChoosedDir = EDirection::Right;
                        break;
                    case GLFW_KEY_D:
                        if (g_gameInstance->m_snakeLastDir != EDirection::Left) g_gameInstance->m_snakeChoosedDir = EDirection::Right;
                        break;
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

void SnakeGame::restartGame()
{
    spawnSnake();
    spawnFruit();
    m_gameSpeed = m_gameSpeedAtStart;
    m_snakeChoosedDir = EDirection::Right;
    m_snakeLastDir = EDirection::Right;
    m_gameStarted = true;
    m_gameOver = false;
    m_score = 0;
}

void SnakeGame::spawnSnake()
{
    m_snake.reset();
    m_snake = std::make_unique<Snake>();
}

void SnakeGame::spawnFruit()
{
    const auto body = m_snake->getSnakepositions();
    if (body.size() <= 1)
    {
        std::cout << "Error:Snake body has zero segments!!!" << std::endl;
        return;
    }

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distX(0, m_gameSettings.c_gridWidth - 1);
    std::uniform_int_distribution<> distY(0, m_gameSettings.c_gridHeight - 1);

    while (true)
    {
        Vec2i newFruit(distX(gen), distY(gen));

        bool validPosition = true;
        for (const auto& bodyPart : body)
        {
            if (bodyPart == newFruit)
            {
                validPosition = false;
                break;
            }
        }

        if (validPosition)
        {
            m_fruit = newFruit;
            break;
        }
    }
}

void SnakeGame::checkCollisions()
{
    const auto body = m_snake->getSnakepositions();
    if (body.size() <= 1)
    {
        std::cout << "Error:Snake body has zero segments!!!" << std::endl;
        return;
    }

    const auto head = body[0];

    // border collision
    if (head.x < 0 || head.x >= m_gameSettings.c_gridWidth || head.y < 0 || head.y >= m_gameSettings.c_gridHeight)
    {
        m_gameOver = true;
        return;
    }

    // self collision
    for (int i = 1; i < body.size(); i++)
    {
        if (head.x == body[i].x && head.y == body[i].y)
        {
            m_gameOver = true;
            return;
        }
    }

    // checkfruit collision
    if (head == m_fruit)
    {
        // score
        m_snake->snakeGrow();
        m_score += 100;
        spawnFruit();
        if (m_score % 200 == 0 && m_gameSpeed > 0.05f)
        {
            m_gameSpeed -= 0.01f;
        }
    }
}

void SnakeGame::updateGame(float& deltaTime)
{
    if (!m_gameStarted || m_gameOver) return;

    m_timeSinceLastUpdate += deltaTime;
    if (m_timeSinceLastUpdate >= m_gameSpeed)  // gametick
    {
        m_timeSinceLastUpdate = 0.f;

        m_snakeLastDir = m_snakeChoosedDir;
        m_snake->ChangeDirection(m_snakeLastDir);
        checkCollisions();
    }
}

void SnakeGame::renderGame()
{
    if (m_gameStarted)
    {
        m_snakeRender->renderAll(m_gameStarted, m_gameOver, m_score, m_snake->getSnakepositions(), m_fruit);
    }
    else
    {
        m_snakeRender->renderAll(m_gameStarted, m_gameOver, m_score, std::vector<Vec2i>{}, Vec2i{});
    }
}