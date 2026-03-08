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
    void updateGame(const float& deltaTime);
    void renderGame();
    std::unique_ptr<Render> m_pacmanRender;
};

}  // namespace DustPacman