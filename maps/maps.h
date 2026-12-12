#ifndef MAP_H
#define MAP_H

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Brick.h"
using namespace std;

// A pre-rendered 3-column cell drawn on top of the map.
struct Sprite
{
    int x, y;
    string cell;
};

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

    // Clears the screen and moves the cursor to the top-left.
    static void clearScreen()
    {
        cout << "\033[H\033[2J" << flush;
    }

    // Priority: player > sprites (enemies) > bricks. Later sprites draw over earlier ones.
    string render(int playerX = -1, int playerY = -1,
                  const vector<Sprite>& sprites = {}) const
    {
        ostringstream out;
        const int h = static_cast<int>(map.size());
        const int w = static_cast<int>(map[0].size());

        out << "\033[38;5;245m╔";
        for (int j = 0; j < w * 3; j++) out << "═";
        out << "╗\033[0m\n";

        for (int i = 0; i < h; i++)
        {
            out << "\033[38;5;245m║\033[0m";
            for (int j = 0; j < w; j++)
            {
                if (i == playerX && j == playerY)
                {
                    out << Brick::renderPlayer();
                    continue;
                }

                const string* overlay = nullptr;
                for (const auto& s : sprites)
                    if (s.x == i && s.y == j)
                        overlay = &s.cell;

                if (overlay) out << *overlay;
                else         out << map[i][j].render(i, j);
            }
            out << "\033[38;5;245m║\033[0m\n";
        }

        out << "\033[38;5;245m╚";
        for (int j = 0; j < w * 3; j++) out << "═";
        out << "╝\033[0m\n";

        out << Brick(Type::WALL).render(0, 0)      << " Wall  "
            << Brick(Type::TOKEN).render(0, 0)     << " Token  "
            << Brick(Type::START).render(0, 0)     << " Start  "
            << Brick(Type::EXIT).render(0, 0)      << " Exit  "
            << Brick(Type::SAFE_ZONE).render(0, 0) << " Safe  "
            << Brick(Type::RISK_ZONE).render(0, 0) << " Risk  "
            << Brick::renderPlayer()               << " You  "
            << "2/3/4 = Enemy year\n";

        return out.str();
    }

    void print() const { cout << render() << flush; }

    void print(int playerX, int playerY,
               const vector<Sprite>& sprites = {}) const
    {
        cout << render(playerX, playerY, sprites) << flush;
    }

    // Draws the map with the player and every enemy in the container.
    // Works with vector<unique_ptr<Enemy>>, vector<Enemy*>, etc.
    // Each element only needs getX(), getY() and cell().
    template <typename EnemyList>
    void renderEnemies(int playerX, int playerY,
                       const EnemyList& enemies) const
    {
        vector<Sprite> sprites;
        sprites.reserve(enemies.size());

        for (const auto& e : enemies)
            sprites.push_back({ e->getX(), e->getY(), e->cell() });

        print(playerX, playerY, sprites);
    }
};

#endif