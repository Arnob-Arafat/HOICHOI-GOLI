
#ifndef MAP_H
#define MAP_H

#include <iostream>
#include <vector>
#include "Brick.h"

using namespace std;

class Maps
{
private:
    vector<vector<Brick>> map;

public:

    Maps(int len)
    {
        map = vector<vector<Brick>>(
            len, vector<Brick>(len, Brick(Type::EMPTY))
        );
    }

    void insert(Type type, int x, int y)
    {
        map[x][y].setBrick(type);
    }

    void remove(int x, int y)
    {
        map[x][y].setBrick(Type::EMPTY);
    }

    void print() const
    {
        for (const auto& row : map)
        {
            for (const auto& brick : row)
            {
                brick.getSymbol();
            }

            cout << "\n";
        }
    }

    void generateMap()
    {
        const int n = 50;

        // 1. Create outer boundary
        for (int i = 0; i < n; i++)
        {
            map[0][i].setBrick(Type::WALL);
            map[n-1][i].setBrick(Type::WALL);
            map[i][0].setBrick(Type::WALL);
            map[i][n-1].setBrick(Type::WALL);
        }

        // 2. Horizontal walls with openings
        for (int r = 7; r <= 42; r += 7)
        {
            for (int c = 1; c < n-1; c++)
            {
                // Leave two openings in every horizontal wall
                if (c != (r % 7 == 0 ? 10 + r/2 : 10) &&
                    c != (r % 14 == 0 ? 38 : 25))
                {
                    map[r][c].setBrick(Type::WALL);
                }
            }
        }

        // 3. Vertical walls with openings
        for (int c = 8; c <= 40; c += 8)
        {
            for (int r = 1; r < n-1; r++)
            {
                // Alternate the corridor openings
                if (r != 5 + c/2 && r != 30 + c/4)
                {
                    map[r][c].setBrick(Type::WALL);
                }
            }
        }

        // 4. Start and exit
        map[2][2].setBrick(Type::START);
        map[47][47].setBrick(Type::EXIT);

        // 5. Safe zones
        map[24][24].setBrick(Type::SAFE_ZONE);
        map[4][42].setBrick(Type::SAFE_ZONE);
        map[44][5].setBrick(Type::SAFE_ZONE);

        // 6. Risk zones
        map[10][39].setBrick(Type::RISK_ZONE);
        map[39][10].setBrick(Type::RISK_ZONE);
        map[24][43].setBrick(Type::RISK_ZONE);
        map[43][24].setBrick(Type::RISK_ZONE);

        // 7. Token locations
        int tokens[][2] =
        {
            {3,5}, {3,15}, {3,30}, {3,45},
            {5,20}, {5,35},
            {9,3}, {9,15}, {9,30}, {9,45},
            {12,5}, {12,20}, {12,35},
            {16,3}, {16,15}, {16,30}, {16,45},
            {19,5}, {19,20}, {19,35},
            {23,3}, {23,15}, {23,35}, {23,45},
            {26,5}, {26,20}, {26,35},
            {30,3}, {30,15}, {30,30}, {30,45},
            {33,5}, {33,20}, {33,35},
            {37,3}, {37,15}, {37,30}, {37,45},
            {40,5}, {40,20}, {40,35},
            {45,3}, {45,15}, {45,30}, {45,43}
        };

        for (auto& token : tokens)
        {
            int x = token[0];
            int y = token[1];

            if (map[x][y].getBrick() == Type::EMPTY)
            {
                map[x][y].setBrick(Type::TOKEN);
            }
        }
    }
};

#endif
