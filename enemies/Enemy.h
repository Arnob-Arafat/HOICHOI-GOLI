#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include "../maps/maps.h"
#include "../maps/Brick.h"

using namespace std;

class Enemy
{
protected:
    int x, y;

    Enemy(int startX, int startY) : x(startX), y(startY) {}

    // Check whether a destination is valid
    bool canMove(const Maps& m, int newX, int newY) const
    {
        if (!m.isInside(newX, newY))
            return false;

        return m.getType(newX, newY) != Type::WALL;
    }

public:
    virtual ~Enemy() = default;

    int getX() const { return x; }
    int getY() const { return y; }

    // Each enemy implements its own detection
    virtual bool detect(const Maps& m, int playerX, int playerY) const = 0;

    // Each enemy implements its own movement
    virtual void move(const Maps& m, int playerX, int playerY) = 0;

    // How this enemy looks on the map
    virtual char label() const = 0;   // single character
    virtual int  color() const = 0;   // 256-color background code

    // Rendering only depends on Brick.h
    string cell() const
    {
        return Brick::renderEnemy(label(), color());
    }
};

#endif