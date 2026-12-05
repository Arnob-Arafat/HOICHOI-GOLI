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

    Type getBrick()
    {
        return type;
    }

    void setBrick(Type t)
    {
        type = t;
    }

    bool HasCollision()
    {
        return (type != Type::EMPTY);
    }

    void getSymbol() const
    {
        switch (type)
        {
            case Type::EMPTY:
                cout << "\033[37m □ \033[0m";
                break;

            case Type::WALL:
                cout << "\033[90m ■ \033[0m";
                break;

            case Type::TOKEN:
                cout << "\033[96m ◆ \033[0m";
                break;

            case Type::START:
                cout << "\033[43;30m A \033[0m";
                break;

            case Type::EXIT:
                cout << "\033[42;30m E \033[0m";
                break;

            case Type::SAFE_ZONE:
                cout << "\033[43;31m S \033[0m";
                break;

            case Type::RISK_ZONE:
                cout << "\033[41;32m L \033[0m";
                break;
        }
    }
};

#endif