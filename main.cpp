
#include <iostream>
using namespace std;



#include "maps/maps.h"
#include "characters/Player.h"


// TODO generate decent map

int main()
{
    Maps gameMap(10);

    // 1. Outer boundary
    for (int i = 0; i < 10; i++)
    {
        gameMap.insert(Type::WALL, 0, i);
        gameMap.insert(Type::WALL, 9, i);
        gameMap.insert(Type::WALL, i, 0);
        gameMap.insert(Type::WALL, i, 9);
    }

    // 2. Internal walls
    int walls[][2] =
    {
        {2,2}, {2,3}, {2,4}, {2,5}, {2,6},
        {3,2}, {4,2},
        {3,4}, {4,4}, {5,4},
        {2,7}, {3,7}, {4,7},
        {6,2}, {6,3}, {6,4}, {6,7},
        {7,2}, {7,7}
    };

    for (auto& wall : walls)
    {
        gameMap.insert(Type::WALL, wall[0], wall[1]);
    }

    // 3. Start and exit
    gameMap.insert(Type::START, 1, 1);
    gameMap.insert(Type::EXIT, 8, 8);

    // 4. Tokens
    int tokens[][2] =
    {
        {1,3}, {1,6},
        {3,3}, {3,5},
        {3,8},
        {5,5}, {5,7},
        {7,5}, {8,3}
    };

    for (auto& token : tokens)
    {
        gameMap.insert(Type::TOKEN, token[0], token[1]);
    }

    // 5. Safe zones
    gameMap.insert(Type::SAFE_ZONE, 5, 8);
    gameMap.insert(Type::SAFE_ZONE, 7, 3);

    // 6. Risk zones
    gameMap.insert(Type::RISK_ZONE, 1, 5);
    gameMap.insert(Type::RISK_ZONE, 5, 6);

    // 7. Initialize player
    Player player(1, 1);

    // 8. Display map
    gameMap.print(player.getX(), player.getY());

    return 0;
}
