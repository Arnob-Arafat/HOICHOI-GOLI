#ifndef BRICK_H
#define BRICK_H

#include <string>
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
    explicit Brick(Type t = Type::EMPTY) : type(t) {}

    Type getBrick() const { return type; }
    void setBrick(Type t) { type = t; }
    bool HasCollision() const { return type != Type::EMPTY; }

    // Every cell is exactly 3 columns wide.
    // (x, y) is only used to draw the checkerboard floor.
    string render(int x, int y) const
    {
        const char* RESET = "\033[0m";
        const bool dark = (x + y) % 2 == 0;
        const string floorBg = dark ? "\033[48;5;235m" : "\033[48;5;236m";

        switch (type)
        {
                        case Type::ENEMY_2ND:
                return string("\033[1;38;5;231;48;5;160m 2 ") + RESET;

            case Type::ENEMY_3RD:
                return string("\033[1;38;5;231;48;5;93m 3 ") + RESET;

            case Type::ENEMY_4TH:
                return string("\033[1;38;5;16;48;5;208m 4 ") + RESET;
            case Type::EMPTY:
                return floorBg + "\033[38;5;240m · " + RESET;

            case Type::WALL:
                return string("\033[38;5;240;48;5;250m▒▒▒") + RESET;

            case Type::TOKEN:
                return floorBg + "\033[1;38;5;51m ✦ " + RESET;

            case Type::START:
                return string("\033[1;38;5;46;48;5;22m ⚑ ") + RESET;

            case Type::EXIT:
                return string("\033[1;38;5;16;48;5;220m E ") + RESET;

            case Type::SAFE_ZONE:
                return string("\033[1;38;5;255;48;5;28m + ") + RESET;

            case Type::RISK_ZONE:
                return string("\033[1;38;5;226;48;5;124m ! ") + RESET;
        }
        return "   ";
    }

    static string renderPlayer()
    {
        return "\033[1;38;5;231;48;5;201m P \033[0m";
    }
};

#endif