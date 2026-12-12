#ifndef SECOND_YEAR_H
#define SECOND_YEAR_H

#include "Enemy.h"
#include <cstdlib>

using namespace std;

class SecondYear : public Enemy
{
public:
    SecondYear(int startX, int startY)
        : Enemy(startX, startY)
    {
    }

    bool detect(const Maps& m, int playerX, int playerY) const override
    {
        return abs(playerX - x) <= 1 &&
               abs(playerY - y) <= 1;
    }

    void move(const Maps& m, int playerX, int playerY) override
    {
        int dx = playerX - x;
        int dy = playerY - y;

        // Prioritize horizontal movement
        if (dy != 0)
        {
            int newY = y + (dy > 0 ? 1 : -1);

            if (canMove(m, x, newY))
            {
                y = newY;
                return;
            }
        }

        // Try vertical movement if horizontal is blocked
        if (dx != 0)
        {
            int newX = x + (dx > 0 ? 1 : -1);

            if (canMove(m, newX, y))
                x = newX;
        }
    }

    char label() const override { return '2'; }
    int  color() const override { return 166; }   // orange
};

#endif