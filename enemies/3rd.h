#ifndef THIRD_YEAR_H
#define THIRD_YEAR_H

#include "Enemy.h"
#include <cstdlib>

using namespace std;

class ThirdYear : public Enemy
{
public:
    ThirdYear(int startX, int startY)
        : Enemy(startX, startY)
    {
    }

    bool detect(const Maps& m, int playerX, int playerY) const override
    {
        return playerX == x || playerY == y;
    }

    void move(const Maps& m, int playerX, int playerY) override
    {
        int dx = playerX - x;
        int dy = playerY - y;

        int stepX = (dx > 0) - (dx < 0);
        int stepY = (dy > 0) - (dy < 0);

        // Try diagonal movement first
        if (dx != 0 && dy != 0)
        {
            if (canMove(m, x + stepX, y + stepY))
            {
                x += stepX;
                y += stepY;
                return;
            }
        }

        // Try horizontal movement
        if (dy != 0 && canMove(m, x, y + stepY))
        {
            y += stepY;
            return;
        }

        // Try vertical movement
        if (dx != 0 && canMove(m, x + stepX, y))
        {
            x += stepX;
        }
    }

    char label() const override { return '3'; }
    int  color() const override { return 90; }    // purple
};

#endif