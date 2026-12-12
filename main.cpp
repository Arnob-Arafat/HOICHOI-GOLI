#include <iostream>
#include <string>
<<<<<<< HEAD
#include <cstddef>
=======
#include <vector>
#include <memory>
#include <cstddef>

>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
using namespace std;

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "maps/maps.h"
#include "characters/Player.h"

<<<<<<< HEAD
const int MAP_SIZE = 12;

=======
#include "enemies/Enemy.h"
#include "enemies/2nd.h"
#include "enemies/3rd.h"
#include "enemies/4th.h"

const int MAP_SIZE = 12;
const int LEVEL_COUNT = 4;

>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
struct Position
{
    int x;
    int y;
};

<<<<<<< HEAD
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
=======
// --------------------------------------------------
// PLACE TILES
// --------------------------------------------------

template <size_t N>
void place(Maps& m, Type type, const int (&points)[N][2])
{
    for (const auto& p : points)
        m.insert(type, p[0], p[1]);
}

// --------------------------------------------------
// CREATE ENEMIES AS SEPARATE OBJECTS
// --------------------------------------------------

template <typename T, size_t N>
void addEnemies(
    vector<unique_ptr<Enemy>>& enemies,
    const int (&points)[N][2]
)
{
    for (const auto& p : points)
    {
        enemies.push_back(
            make_unique<T>(p[0], p[1])
        );
    }
}

// --------------------------------------------------
// BASE MAP
// --------------------------------------------------

void baseMap(Maps& m)
{
    for (int i = 0; i < MAP_SIZE; i++)
    {
        for (int j = 0; j < MAP_SIZE; j++)
        {
            m.insert(Type::EMPTY, i, j);
        }
    }
>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a

    for (int i = 0; i < MAP_SIZE; i++)
    {
        m.insert(Type::WALL, 0, i);
        m.insert(Type::WALL, MAP_SIZE - 1, i);
        m.insert(Type::WALL, i, 0);
        m.insert(Type::WALL, i, MAP_SIZE - 1);
    }
}

<<<<<<< HEAD
// LEVEL 1: THE Mechar Chipa
Position buildLevel1(Maps& m)
=======
// --------------------------------------------------
// LEVEL 1: THE Mechar Chipa
// --------------------------------------------------

Position buildLevel1(
    Maps& m,
    vector<unique_ptr<Enemy>>& enemies
)
>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
{
    baseMap(m);

    int walls[][2] =
    {
        {2,2}, {2,3}, {2,7}, {2,8},
        {4,3}, {4,4}, {4,6}, {4,7},
        {6,3}, {6,5}, {6,6}, {6,8},
        {8,3}, {8,4}, {8,8}, {8,9}
    };
<<<<<<< HEAD
    int tokens[][2] =
    {
        {1,4}, {2,10}, {3,2}, {5,1}, {5,8}, {7,2}, {7,10}, {9,2}
    };
    int safe[][2]   = { {5,3} };
    int risk[][2]   = { {7,5} };
=======

    int tokens[][2] =
    {
        {1,4}, {2,10}, {3,2}, {5,1},
        {5,8}, {7,2}, {7,10}, {9,2}
    };

    int safe[][2] = { {5,3} };
    int risk[][2] = { {7,5} };

    // Enemy spawn positions
>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
    int enemy2[][2] = { {3,7} };

    place(m, Type::WALL, walls);
    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);
<<<<<<< HEAD
    place(m, Type::ENEMY_2ND, enemy2);

    m.insert(Type::START, 1, 1);
    m.insert(Type::EXIT, 9, 10);
    return {1, 1};
}
// LEVEL 2: THE Kolomeshwar Goli
Position buildLevel2(Maps& m)
=======

    addEnemies<SecondYear>(enemies, enemy2);

    m.insert(Type::START, 1, 1);
    m.insert(Type::EXIT, 9, 10);

    return {1, 1};
}

// --------------------------------------------------
// LEVEL 2: THE Kolomeshwar Goli
// --------------------------------------------------

Position buildLevel2(
    Maps& m,
    vector<unique_ptr<Enemy>>& enemies
)
>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
{
    baseMap(m);

    int walls[][2] =
    {
        {1,5},
        {2,2}, {2,3}, {2,5}, {2,7}, {2,8}, {2,10},
        {3,3},
        {4,2}, {4,3}, {4,4}, {4,5}, {4,6}, {4,8}, {4,9},
        {6,2}, {6,4}, {6,5}, {6,6}, {6,8}, {6,10},
        {7,2}, {7,6},
        {8,2}, {8,4}, {8,5}, {8,7}, {8,9},
        {9,4},
        {10,2}, {10,3}
    };
<<<<<<< HEAD
    int tokens[][2] =
    {
        {1,8}, {3,2}, {3,9}, {5,1}, {7,3}, {7,10}, {9,1}, {10,9}
    };
    int safe[][2]   = { {5,8} };
    int risk[][2]   = { {9,7} };
    int enemy2[][2] = { {3,6}, {5,4}, {9,5} };
=======

    int tokens[][2] =
    {
        {1,8}, {3,2}, {3,9}, {5,1},
        {7,3}, {7,10}, {9,1}, {10,9}
    };

    int safe[][2] = { {5,8} };
    int risk[][2] = { {9,7} };

    int enemy2[][2] =
    {
        {3,6}, {5,4}, {9,5}
    };
>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a

    place(m, Type::WALL, walls);
    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);
<<<<<<< HEAD
    place(m, Type::ENEMY_2ND, enemy2);

    m.insert(Type::START, 1, 1);
    m.insert(Type::EXIT, 9, 10);
    return {1, 1};
}

Position buildLevel(Maps& m, int level)
{
    switch (level)
    {
        case 0:  return buildLevel1(m);
        default: return buildLevel2(m);
    }
}
=======

    addEnemies<SecondYear>(enemies, enemy2);

    m.insert(Type::START, 1, 1);
    m.insert(Type::EXIT, 9, 10);

    return {1, 1};
}

// --------------------------------------------------
// LEVEL 3
// --------------------------------------------------

Position buildLevel3(
    Maps& m,
    vector<unique_ptr<Enemy>>& enemies
)
{
    baseMap(m);

    int walls[][2] =
    {
        {1,7},
        {2,2}, {2,3}, {2,4}, {2,5}, {2,7}, {2,9},
        {4,2}, {4,3}, {4,5}, {4,7}, {4,9},
        {6,2}, {6,4}, {6,6}, {6,8}, {6,10},
        {8,2}, {8,4}, {8,6}, {8,7}, {8,9}
    };

    int tokens[][2] =
    {
        {1,8}, {3,2}, {5,1},
        {7,2}, {7,8}, {9,1}
    };

    int safe[][2] = { {5,3} };
    int risk[][2] = { {7,4} };

    int enemy2[][2] = { {9,4} };

    int enemy3[][2] =
    {
        {3,7}, {5,9}
    };

    int enemy4[][2] = { {10,9} };

    place(m, Type::WALL, walls);
    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);

    addEnemies<SecondYear>(enemies, enemy2);
    addEnemies<ThirdYear>(enemies, enemy3);
    addEnemies<FourthYear>(enemies, enemy4);

    m.insert(Type::START, 1, 1);
    m.insert(Type::EXIT, 9, 10);

    return {1, 1};
}

// --------------------------------------------------
// LEVEL 4: FINAL MAP
// --------------------------------------------------

Position buildLevel4(
    Maps& m,
    vector<unique_ptr<Enemy>>& enemies
)
{
    baseMap(m);

    int walls[][2] =
    {
        {1,4}, {1,8},
        {2,2}, {2,4}, {2,6}, {2,7}, {2,9},
        {3,2}, {3,9},
        {4,2}, {4,3}, {4,4}, {4,5}, {4,7}, {4,9},
        {6,2}, {6,3}, {6,5}, {6,7}, {6,8}, {6,10},
        {8,2}, {8,4}, {8,5}, {8,7}, {8,9}
    };

    int tokens[][2] =
    {
        {1,5}, {1,9}, {3,3}, {3,8}, {5,1},
        {5,10}, {7,2}, {7,10}, {9,1}, {10,2}
    };

    int safe[][2] =
    {
        {5,4}, {9,4}
    };

    int risk[][2] = { {7,6} };

    int enemy2[][2] =
    {
        {3,6}, {9,3}
    };

    int enemy3[][2] =
    {
        {5,6}, {10,4}
    };

    int enemy4[][2] = { {9,9} };

    place(m, Type::WALL, walls);
    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);

    addEnemies<SecondYear>(enemies, enemy2);
    addEnemies<ThirdYear>(enemies, enemy3);
    addEnemies<FourthYear>(enemies, enemy4);

    m.insert(Type::START, 1, 1);
    m.insert(Type::EXIT, 10, 10);

    return {1, 1};
}

// --------------------------------------------------
// BUILD LEVEL
// --------------------------------------------------

Position buildLevel(
    Maps& m,
    int level,
    vector<unique_ptr<Enemy>>& enemies
)
{
    switch (level)
    {
        case 0:
            return buildLevel1(m, enemies);

        case 1:
            return buildLevel2(m, enemies);

        case 2:
            return buildLevel3(m, enemies);

        case 3:
            return buildLevel4(m, enemies);

        default:
            return {1, 1};
    }
}

// --------------------------------------------------
// DISPLAY ENEMIES
// --------------------------------------------------

void printEnemies(const vector<unique_ptr<Enemy>>& enemies)
{
    cout << "\nENEMIES:\n";

    for (const auto& enemy : enemies)
    {
        cout << "Position: ("
             << enemy->getX() << ", "
             << enemy->getY() << ")\n";
    }
}

// --------------------------------------------------
// MAIN
// --------------------------------------------------
>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

<<<<<<< HEAD
   const int LEVEL_COUNT = 2;

    string levelNames[LEVEL_COUNT] =
    {
        " Mechar Chipa",
        " Kolomeshwar Goli"
    };
    for (int level = 0; level < LEVEL_COUNT; level++)
    {
        Maps gameMap(MAP_SIZE);
        Position start = buildLevel(gameMap, level);

        Player player(start.x, start.y);

        cout << "\n====== LEVEL " << level + 1 << ": "
             << levelNames[level] << " ======\n";

        gameMap.print(player.getX(), player.getY());

=======
    string levelNames[LEVEL_COUNT] =
    {
        "Mechar Chipa",
        "Kolomeshwar Goli",
        "Map 3",
        "Final Map"
    };

    for (int level = 0; level < LEVEL_COUNT; level++)
    {
        Maps gameMap(MAP_SIZE);

        // Each level owns its own enemy objects
        vector<unique_ptr<Enemy>> enemies;

        Position start = buildLevel(
            gameMap,
            level,
            enemies
        );

        Player player(start.x, start.y);

        cout << "\n====== LEVEL " << level + 1
             << ": " << levelNames[level]
             << " ======\n";

        gameMap.print(player.getX(), player.getY());

        printEnemies(enemies);

>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
        if (level < LEVEL_COUNT - 1)
            cout << "\nPress Enter for the next level...";
        else
            cout << "\nPress Enter to finish...";

        string line;
<<<<<<< HEAD
=======

>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
        if (!getline(cin, line))
            return 0;

        cout << "\n";
    }

    cout << "\n********************************\n";
    cout << "       YOU WON HOICHOI GOLI!     \n";
<<<<<<< HEAD
    cout << "      ALL " << LEVEL_COUNT << " LEVELS COMPLETED!   \n";
=======
    cout << "      ALL " << LEVEL_COUNT
         << " LEVELS COMPLETED!   \n";
>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
    cout << "********************************\n";

    return 0;
}