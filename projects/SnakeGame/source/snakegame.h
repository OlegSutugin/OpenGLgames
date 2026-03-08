#pragma once
#include <memory>
#include "types.h"

namespace DustSnake
{
class Render;
class Snake;

class SnakeGame final
{
public:
    SnakeGame();
    ~SnakeGame();

private:
    GameSettings m_gameSettings;

    void startGame();
    void restartGame();
    void spawnSnake();
    void spawnFruit();
    void checkCollisions();
    void updateGame(float& deltaTime);
    void renderGame();

    std::unique_ptr<Render> m_snakeRender;
    std::unique_ptr<Snake> m_snake;

    /*game*/
    bool m_gameStarted{false};
    bool m_gameOver{false};
    int m_score{0};
    int m_currentDifficulty{1};
    float m_timeSinceLastUpdate{0.f};
    float m_gameSpeed{0.f};
    float m_gameSpeedAtStart{0.f};
    EDirection m_snakeChoosedDir = EDirection::Right;
    EDirection m_snakeLastDir = EDirection::Right;
    Vec2i m_fruit{};
};

}  // namespace DustSnake