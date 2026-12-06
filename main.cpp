
#include "characters/Player.h"


// TODO generate decent map

#include <iostream>
#include <string>
#include "maps/maps.h"


using namespace std;

// Convert a character into a Brick type
Type getTileType(char c)
{
    switch (c)
    {
        case '#': return Type::WALL;
        case 'T': return Type::TOKEN;
        case 'A': return Type::START;
        case 'E': return Type::EXIT;
        case 'S': return Type::SAFE_ZONE;
        case 'L': return Type::RISK_ZONE;
        default:  return Type::EMPTY;
    }
}

// Load a handcrafted 10x10 map
void loadMap(Maps& m, const string layout[10])
{
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            m.insert(getTileType(layout[i][j]), i, j);
        }
    }
}


// MAP 1: THE BEGINNING
const string map1[10] =
{
    "##########",
    "#A.T....T#",
    "#.##.##..#",
    "#...T....#",
    "###.##.#.#",
    "#T..S..T.#",
    "#.####...#",
    "#...T.L..#",
    "#T......E#",
    "##########"
};


// MAP 2: THE LABYRINTH
const string map2[10] =
{
    "##########",
    "#A..#...T#",
    "###.#.##.#",
    "#T..#....#",
    "#.###.##.#",
    "#...S..T.#",
    "#.#####..#",
    "#T....#L.#",
    "#...T...E#",
    "##########"
};


// MAP 3: THE TRAP
const string map3[10] =
{
    "##########",
    "#A.T...#T#",
    "#.###..#.#",
    "#...#..#.#",
    "###.#.##.#",
    "#T..L....#",
    "#.#####..#",
    "#S...#T..#",
    "#....T..E#",
    "##########"
};



// MAP 4: THE FINAL RACE
const string map4[10] =
{
    "##########",
    "#A.T....T#",
    "#.##.##..#",
    "#...#....#",
    "###.#.##.#",
    "#T..L..T.#",
    "#.####.#.#",
    "#S...#...#",
    "#T..T...E#",
    "##########"
};







int main()
{
    const string* levels[4] = {map1, map2, map3, map4};

    string levelNames[4] =
    {
        "The Beginning",
        "The Labyrinth",
        "The Trap",
        "The Final Race"
    };

    for (int level = 0; level < 4; level++)
    {
        Maps gameMap(10);
        loadMap(gameMap, levels[level]);

        Player player(1, 1);

        cout << "\n====== LEVEL " << level + 1 << " ======\n";
        cout << levelNames[level] << "\n";

        bool levelComplete = false;

        while (!levelComplete)
        {
            gameMap.print(player.getX(), player.getY());

            cout << "\nTokens remaining: "
                 << gameMap.countTokens() << "\n";

            cout << "Command (shamne/pichone/upore/niche): ";

            string command;
            cin >> command;

            bool moved = false;

            if (command == "shamne")
                moved = player.shamne(gameMap);
            else if (command == "pichone")
                moved = player.pichone(gameMap);
            else if (command == "upore")
                moved = player.upore(gameMap);
            else if (command == "niche")
                moved = player.niche(gameMap);
            else if (command == "exit")
                return 0;
            else
            {
                cout << "Invalid command!\n";
                continue;
            }

            if (!moved)
            {
                cout << "You cannot move there!\n";
                continue;
            }

            int x = player.getX();
            int y = player.getY();

            // Collect token
            if (gameMap.getType(x, y) == Type::TOKEN)
            {
                gameMap.remove(x, y);
                cout << "Token collected!\n";
            }

            // Check exit
            if (gameMap.getType(x, y) == Type::EXIT)
            {
                if (gameMap.countTokens() == 0)
                {
                    cout << "\nLevel completed!\n";
                    levelComplete = true;
                }
                else
                {
                    cout << "\nCollect all tokens before reaching the exit!\n";
                }
            }
        }

        if (level < 3)
        {
            cout << "\nLevel " << level + 1 << " unlocked!";
            cout << "\nGet ready for the next level...\n";
        }
    }

    cout << "\n********************************\n";
    cout << "       YOU WON HOICHOI GOLI!     \n";
    cout << "      ALL 4 LEVELS COMPLETED!   \n";
    cout << "********************************\n";

    return 0;
}

