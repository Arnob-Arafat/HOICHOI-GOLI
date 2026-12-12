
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
        if (isInside(x, y))
            map[x][y].setBrick(type);
    }

    void remove(int x, int y)
    {
        if (isInside(x, y))
            map[x][y].setBrick(Type::EMPTY);
    }

    void print() const
    {
        for (const auto& row : map)
        {
            for (const auto& brick : row)
            {
                brick.printBrick();
            }

            cout << "\n";
        }
    }

    bool isInside(int x, int y) const
    {
       return x >= 0 && y >= 0 &&
           x < map.size() && y < map[0].size();
    }

    Type getType(int x, int y) const
    {
        return map[x][y].getBrick();
    }
int countTokens() const
{
    int count = 0;

    for (const auto& row : map)
    {
        for (const auto& brick : row)
        {
            if (brick.getBrick() == Type::TOKEN)
                count++;
        }
    }

    return count;
}
    void print(int playerX, int playerY) const
    {
        for (int i = 0; i < map.size(); i++)
        {
            for (int j = 0; j < map[i].size(); j++)
            {
                if (i == playerX && j == playerY)
                {
                    cout << "\033[92m P \033[0m";
                }
                else
                {
                    map[i][j].printBrick();
                }
            }
            cout << "\n";
        }
    }
};

#endif
