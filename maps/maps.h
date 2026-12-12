#ifndef MAP_H
#define MAP_H

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Brick.h"
using namespace std;

class Maps
{
private:
    vector<vector<Brick>> map;

public:
    explicit Maps(int len)
        : map(len, vector<Brick>(len, Brick(Type::EMPTY))) {}

    void insert(Type type, int x, int y)
    {
        if (isInside(x, y))
            map[x][y].setBrick(type);
    }

    void remove(int x, int y)
    {
        if (isInside(x, y))
            map[x][y].setBrick(Type::EMPTY);
    }

    bool isInside(int x, int y) const
    {
        return x >= 0 && y >= 0 &&
               x < static_cast<int>(map.size()) &&
               y < static_cast<int>(map[0].size());
    }

    // Out-of-bounds counts as a wall, so movement checks stay simple.
    Type getType(int x, int y) const
    {
        return isInside(x, y) ? map[x][y].getBrick() : Type::WALL;
    }

        int countTokens() const
    {
        int count = 0;

        for (const auto& row : map)
            for (const auto& brick : row)
                if (brick.getBrick() == Type::TOKEN)
                    count++;

        return count;
    }
    // Clears the screen and moves the cursor to the top-left.
    static void clearScreen()
    {
        cout << "\033[H\033[2J" << flush;
    }

    // Builds the whole frame as one string so it can be printed in one go.
    // Pass -1, -1 (the default) to draw the map without a player.
    string render(int playerX = -1, int playerY = -1) const
    {
        ostringstream out;
        const int h = static_cast<int>(map.size());
        const int w = static_cast<int>(map[0].size());

        // Top border
        out << "\033[38;5;245m╔";
        for (int j = 0; j < w * 3; j++) out << "═";
        out << "╗\033[0m\n";

        // Rows
        for (int i = 0; i < h; i++)
        {
            out << "\033[38;5;245m║\033[0m";
            for (int j = 0; j < w; j++)
            {
                if (i == playerX && j == playerY)
                    out << Brick::renderPlayer();
                else
                    out << map[i][j].render(i, j);
            }
            out << "\033[38;5;245m║\033[0m\n";
        }

        // Bottom border
        out << "\033[38;5;245m╚";
        for (int j = 0; j < w * 3; j++) out << "═";
        out << "╝\033[0m\n";

        // Legend
        out << Brick(Type::WALL).render(0, 0)      << " Wall  "
            << Brick(Type::TOKEN).render(0, 0)     << " Token  "
            << Brick(Type::START).render(0, 0)     << " Start  "
            << Brick(Type::EXIT).render(0, 0)      << " Exit  "
            << Brick(Type::SAFE_ZONE).render(0, 0) << " Safe  "
            << Brick(Type::RISK_ZONE).render(0, 0) << " Risk  "
            << Brick::renderPlayer()               << " You\n";

        return out.str();
    }

    void print() const
    {
        cout << render() << flush;
    }

    void print(int playerX, int playerY) const
    {
        cout << render(playerX, playerY) << flush;
    }
};

#endif