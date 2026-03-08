#include "snake.h"
#include <iostream>

DustSnake::Snake::Snake()
{
    m_bodyPos = {Vec2i(5, 10), Vec2i(4, 10), Vec2i(3, 10)};
}

DustSnake::Snake::~Snake()
{
    m_bodyPos.clear();
    m_bodyPos.resize(0);
}

void DustSnake::Snake::ChangeDirection(EDirection dir)
{
    int x = 0, y = 0;
    switch (dir)
    {
        case EDirection::Up: y++; break;
        case EDirection::Down: y--; break;
        case EDirection::Left: x--; break;
        case EDirection::Right: x++; break;
        case EDirection::None: return;
    }
    const Vec2i adder{x, y};

    m_fantomTail = m_bodyPos[m_bodyPos.size() - 1];
    for (int i = m_bodyPos.size() - 1; i > 0; i--)
    {
        m_bodyPos[i] = m_bodyPos[i - 1];
    }
    m_bodyPos[0] = m_bodyPos[0] + adder;
}

void DustSnake::Snake::snakeGrow()
{
    m_bodyPos.push_back(m_fantomTail);
}

std::vector<Vec2i> DustSnake::Snake::getSnakepositions() const
{
    return m_bodyPos;
}
