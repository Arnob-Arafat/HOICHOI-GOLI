#ifndef FOURTH_YEAR_H
#define FOURTH_YEAR_H

#include "Enemy.h"
#include <cstdlib>

using namespace std;

class FourthYear : public Enemy
{
public:
    FourthYear(int startX, int startY)
        : Enemy(startX, startY)
    {
    }

    bool detect(const Maps& m, int playerX, int playerY) const override
    {
        return abs(playerX - x) <= 2 &&
               abs(playerY - y) <= 2;
    }

    void move(const Maps& m, int playerX, int playerY) override
    {
        int dx = playerX - x;
        int dy = playerY - y;

        // Prioritize horizontal movement
        for (int i = 0; i < 2 && dy != 0; i++)
        {
            int stepY = (dy > 0) ? 1 : -1;

            if (!canMove(m, x, y + stepY))
                break;

            y += stepY;
            dy = playerY - y;
        }

        // Then try vertical movement
        for (int i = 0; i < 2 && dx != 0; i++)
        {
            int stepX = (dx > 0) ? 1 : -1;

            if (!canMove(m, x + stepX, y))
                break;

            x += stepX;
            dx = playerX - x;
        }
    }

    char label() const override { return '4'; }
    int  color() const override { return 160; }   // red
};

#endif