#include "maps.h"

int main()
{
    Maps m(5);

    m.insert(Type::WALL, 0, 1);
    m.insert(Type::TOKEN, 2, 3);
    m.insert(Type::START, 4, 0);
    m.insert(Type::EXIT, 4, 4);
    m.insert(Type::SAFE_ZONE, 0, 0);
    m.insert(Type::RISK_ZONE, 3, 4);
    m.print();

    m.remove(2, 3);

    cout << "\nAfter removing token:\n";

    m.print();
}