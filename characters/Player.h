
#ifndef PLAYER_H
#define PLAYER_H

#include "../maps/maps.h"

class Player
{
private:
    int x, y;

public:

    // Constructor
    Player(int startX, int startY)
    {
        x = startX;
        y = startY;
    }

    // Getters
    int getX() const
    {
        return x;
    }

    int getY() const
    {
        return y;
    }

    // Movement
    bool move(Maps& m, int dx, int dy)
    {
        int newX = x + dx;
        int newY = y + dy;

        if (!m.isInside(newX, newY))
            return false;

        if (m.getType(newX, newY) == Type::WALL)
            return false;

        x = newX;
        y = newY;

        return true;
    }


    // Movement commands

    bool shamne(Maps& m)
    {
        return move(m, 0, 1);
    }

    bool pichone(Maps& m)
    {
        return move(m, 0, -1);
    }

    bool upore(Maps& m)
    {
        return move(m, -1, 0);
    }

    bool niche(Maps& m)
    {
        return move(m, 1, 0);
    }

};

#endif
