#ifndef BRICK_H
#define BRICK_H

#include <iostream>
using namespace std;

enum class Type
{
    EMPTY,
    WALL,
    TOKEN,
    START,
    EXIT,
    SAFE_ZONE,
    RISK_ZONE,
    ENEMY_2ND,
    ENEMY_3RD,
    ENEMY_4TH,
};

class Brick
{
    private:
    Type type;

    public:
    Brick(Type t)
    {
        type = t;
    }

    Type getBrick() const
    {
        return type;
    }

    void setBrick(Type t)
    {
        type = t;
    }

    bool HasCollision() const
    {
        return (type != Type::EMPTY);
    }

    void printBrick() const
    {
        switch (type)
        {
            case Type::EMPTY:
                cout << "\033[97m . \033[0m";
                break;

            case Type::WALL:
                cout << "\033[97m███\033[0m";
                break;

            case Type::TOKEN:
                cout << "\033[96m ✦ \033[0m";
                break;

            case Type::START:
                cout << "🏁 ";
                break;

            case Type::EXIT:
                cout << "\033[42;97m E \033[0m";
                break;

            case Type::SAFE_ZONE:
                cout << "\033[43;31m S \033[0m";
                break;

            case Type::RISK_ZONE:
                cout << "\033[41;32m L \033[0m";
                break;
<<<<<<< HEAD
                 case Type::ENEMY_2ND:
                cout << "\033[91m 2 \033[0m";
                break;

            case Type::ENEMY_3RD:
                cout << "\033[95m 3 \033[0m";
                break;

            case Type::ENEMY_4TH:
                cout << "\033[93m 4 \033[0m";
                break;
=======

>>>>>>> 9edd61606b30dcc043a553d8afbcbde0ba73039a
        }
    }
};

#endif