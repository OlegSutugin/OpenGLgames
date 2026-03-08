#pragma once
#include "types.h"
#include <vector>

namespace DustSnake
{

class Snake final
{
public:
    Snake();
    ~Snake();

    void ChangeDirection(EDirection dir);
    void snakeGrow();
    std::vector<Vec2i> getSnakepositions() const;

private:
    std::vector<Vec2i> m_bodyPos{};
    Vec2i m_fantomTail{};
    EDirection m_snakeDir = EDirection::None;
};

}  // namespace DustSnake