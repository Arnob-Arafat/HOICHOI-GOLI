#include <iostream>
#include <string>
#include <cstddef>
using namespace std;

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "maps/maps.h"
#include "characters/Player.h"

const int MAP_SIZE = 12;

struct Position
{
    int x;
    int y;
};

// Insert one tile type at every coordinate in the array
template <size_t N>
void place(Maps& m, Type type, const int (&points)[N][2])
{
    for (auto& p : points)
        m.insert(type, p[0], p[1]);
}

// Empty floor + outer boundary shared by every level
void baseMap(Maps& m)
{
    for (int i = 0; i < MAP_SIZE; i++)
        for (int j = 0; j < MAP_SIZE; j++)
            m.insert(Type::EMPTY, i, j);

    for (int i = 0; i < MAP_SIZE; i++)
    {
        m.insert(Type::WALL, 0, i);
        m.insert(Type::WALL, MAP_SIZE - 1, i);
        m.insert(Type::WALL, i, 0);
        m.insert(Type::WALL, i, MAP_SIZE - 1);
    }
}

// LEVEL 1: THE Mechar Chipa
Position buildLevel1(Maps& m)
{
    baseMap(m);

    int walls[][2] =
    {
        {2,2}, {2,3}, {2,7}, {2,8},
        {4,3}, {4,4}, {4,6}, {4,7},
        {6,3}, {6,5}, {6,6}, {6,8},
        {8,3}, {8,4}, {8,8}, {8,9}
    };
    int tokens[][2] =
    {
        {1,4}, {2,10}, {3,2}, {5,1}, {5,8}, {7,2}, {7,10}, {9,2}
    };
    int safe[][2]   = { {5,3} };
    int risk[][2]   = { {7,5} };
    int enemy2[][2] = { {3,7} };

    place(m, Type::WALL, walls);
    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);
    place(m, Type::ENEMY_2ND, enemy2);

    m.insert(Type::START, 1, 1);
    m.insert(Type::EXIT, 9, 10);
    return {1, 1};
}

Position buildLevel(Maps& m, int level)
{
    switch (level)
    {
        default: return buildLevel1(m);
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const int LEVEL_COUNT = 1;

    string levelNames[LEVEL_COUNT] =
    {
        "The Mechar Chipa"
    };

    for (int level = 0; level < LEVEL_COUNT; level++)
    {
        Maps gameMap(MAP_SIZE);
        Position start = buildLevel(gameMap, level);

        Player player(start.x, start.y);

        cout << "\n====== LEVEL " << level + 1 << ": "
             << levelNames[level] << " ======\n";

        gameMap.print(player.getX(), player.getY());

        if (level < LEVEL_COUNT - 1)
            cout << "\nPress Enter for the next level...";
        else
            cout << "\nPress Enter to finish...";

        string line;
        if (!getline(cin, line))
            return 0;

        cout << "\n";
    }

    cout << "\n********************************\n";
    cout << "       YOU WON HOICHOI GOLI!     \n";
    cout << "      ALL " << LEVEL_COUNT << " LEVELS COMPLETED!   \n";
    cout << "********************************\n";

    return 0;
}