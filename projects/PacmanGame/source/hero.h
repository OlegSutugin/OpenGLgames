#pragma once
#include "types.h"
#include <vector>

namespace DustPacman
{

class Hero final
{
public:
    Hero(const Vec2i& pos);
    ~Hero();

    void changePosition(EDirection dir);
    Vec2i getHeroPosition() const;
    EDirection getLastDir() const;
    Vec2i checkNewPosition(EDirection dir) const;

private:
    Vec2i m_heroPos{};
    EDirection m_lastDir = EDirection::None;
};

}  // namespace DustPacman