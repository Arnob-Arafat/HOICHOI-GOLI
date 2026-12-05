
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
};

#endif
