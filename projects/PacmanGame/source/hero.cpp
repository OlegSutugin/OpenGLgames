#include "hero.h"
#include <iostream>

DustPacman::Hero::Hero(const Vec2i& pos) : m_heroPos(pos)
{
    // for enemy
    m_lastDir = static_cast<EDirection>(rand() % 4 + 1);
}

DustPacman::Hero::~Hero()
{
    //
}

void DustPacman::Hero::changePosition(EDirection dir)
{
    m_lastDir = dir;

    // portals
    if (m_heroPos == Vec2i(22, 11) && dir == EDirection::Right)
    {
        m_heroPos = Vec2i(0, 11);
        return;
    }
    if (m_heroPos == Vec2i(0, 11) && dir == EDirection::Left)
    {
        m_heroPos = Vec2i(22, 11);
        return;
    }

    int x = 0, y = 0;
    switch (dir)
    {
        case EDirection::Up: y--; break;
        case EDirection::Down: y++; break;
        case EDirection::Left: x--; break;
        case EDirection::Right: x++; break;
        case EDirection::None: return;
    }
    const Vec2i adder{x, y};

    m_heroPos = m_heroPos + adder;
}

Vec2i DustPacman::Hero::getHeroPosition() const
{
    return m_heroPos;
}

EDirection DustPacman::Hero::getLastDir() const
{
    return m_lastDir;
}

Vec2i DustPacman::Hero::checkNewPosition(EDirection dir) const
{
    // portals
    if (m_heroPos == Vec2i(22, 11) && dir == EDirection::Right)
    {
        return Vec2i(0, 11);
    }
    if (m_heroPos == Vec2i(0, 11) && dir == EDirection::Left)
    {
        return Vec2i(22, 11);
    }

    int x = 0, y = 0;
    switch (dir)
    {
        case EDirection::Up: y--; break;
        case EDirection::Down: y++; break;
        case EDirection::Left: x--; break;
        case EDirection::Right: x++; break;
        case EDirection::None: return m_heroPos;
    }
    const Vec2i adder{x, y};

    return m_heroPos + adder;
}
