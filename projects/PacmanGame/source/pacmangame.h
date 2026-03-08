#pragma once
#include <memory>
#include "types.h"

namespace DustPacman
{
class Render;
class Hero;

class PacmanGame final
{
public:
    PacmanGame();
    ~PacmanGame();

private:
    GameSettings m_gameSettings;

    /*level*/
    std::vector<Vec2i> m_wallPositions{};
    std::vector<Vec2i> m_foodPositions{};

    void initGame();
    void restartGame();
    void loadLevel();
    void spawnHero();
    void spawnEnemies();
    void updateGame(const float& deltaTime);
    std::vector<Vec2i> enemyLocations() const;
    void moveAI();
    EDirection randDir(const std::vector<EDirection>& excludeDirs) const;
    EDirection getOppositeDir(EDirection dir) const;
    void checkEnemyCollisionWithHero();
    void renderGame();

    /*game*/
    bool m_gameStarted{false};
    bool m_gameOver{false};
    bool m_win{false};
    int m_currentDifficulty{1};
    float m_timeSinceLastUpdate{0.f};
    float m_timeSinceLastAIUpdate{0.f};
    float m_playerSpeed{0.f};
    float m_aiSpeed{0.f};
    float m_gameSpeedAtStart{0.f};

    std::unique_ptr<Render> m_pacmanRender;
    std::unique_ptr<Hero> m_pacmanHero;
    std::vector<std::unique_ptr<Hero>> m_enemies;

    EDirection m_pacmanChoosedDir = EDirection::None;
};

}  // namespace DustPacman