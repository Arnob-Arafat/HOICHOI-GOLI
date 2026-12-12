
#ifndef ENEMY_H
#define ENEMY_H

#include "../maps/maps.h"

class Enemy
{
protected:
    int x, y;

    Enemy(int startX, int startY)
    {
        x = startX;
        y = startY;
    }

    // Check whether a destination is valid
    bool canMove(const Maps& m, int newX, int newY) const
    {
        if (!m.isInside(newX, newY))
            return false;

        return m.getType(newX, newY) != Type::WALL;
    }

public:

    virtual ~Enemy() = default;

    int getX() const
    {
        return x;
    }

    int getY() const
    {
        return y;
    }

    // Each enemy implements its own detection
    virtual bool detect(
        const Maps& m,
        int playerX,
        int playerY
    ) const = 0;

    // Each enemy implements its own movement
    virtual void move(
        const Maps& m,
        int playerX,
        int playerY
    ) = 0;
};

#endif
