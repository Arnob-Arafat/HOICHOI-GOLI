#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include <algorithm>
#include <cstddef>
using namespace std;

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "maps/maps.h"
#include "characters/Player.h"
#include "enemies/2nd.h"
#include "enemies/3rd.h"
#include "enemies/4th.h"

// ---------------------------------------------------------------------
//  Legend
//   P  you            ✦  token (collect all of them)
//   E  exit           S  safe zone (seniors lose interest while you stand here)
//   L  risk tile      (big reward, but it wakes every 2nd-year)
//   2  2nd-year       notices you inside a 3x3 area
//   3  3rd-year       notices you along a clear row / column, chases diagonally
//   4  4th-year       notices you inside a 5x5 area, very fast
//
//  A senior needs one turn to notice you, then it chases for a few turns.
//  Stand on S to shake them off.
// ---------------------------------------------------------------------

const int MAP_SIZE   = 20;
const int START_ROW  = 1;
const int START_COL  = 1;
const int MAX_LIVES  = 3;

const int TOKEN_POINTS = 10;
const int RISK_POINTS  = 50;

// How many turns a senior keeps chasing after it last noticed you
const int PATIENCE_2ND = 8;
const int PATIENCE_3RD = 4;
const int PATIENCE_4TH = 3;

const int LEVEL_COUNT = 4;
const char* LEVEL_NAMES[LEVEL_COUNT] =
{
    "The Beginning",
    "The Labyrinth",
    "The Trap",
    "The Final Race"
};

// =====================================================================
//  Map building helpers
// =====================================================================

// Horizontal wall: one row, columns c1..c2
void hLine(Maps& m, int row, int c1, int c2)
{
    for (int c = c1; c <= c2; c++)
        m.insert(Type::WALL, row, c);
}

// Vertical wall: one column, rows r1..r2
void vLine(Maps& m, int col, int r1, int r2)
{
    for (int r = r1; r <= r2; r++)
        m.insert(Type::WALL, r, col);
}

// Solid block of wall
void rect(Maps& m, int r1, int r2, int c1, int c2)
{
    for (int r = r1; r <= r2; r++)
        hLine(m, r, c1, c2);
}

// Insert one tile type at every (row, col) in the array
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

    for (int i = 0; i < MAP_SIZE; i++)
    {
        m.insert(Type::WALL, 0, i);
        m.insert(Type::WALL, MAP_SIZE - 1, i);
        m.insert(Type::WALL, i, 0);
        m.insert(Type::WALL, i, MAP_SIZE - 1);
    }

    m.insert(Type::START, START_ROW, START_COL);
}

// =====================================================================
//  Seniors (enemy objects + chase state)
// =====================================================================

struct Senior
{
    unique_ptr<Enemy> body;
    Type tile;          // how it is drawn on the map
    int year;           // 2, 3 or 4
    int maxPatience;
    int patience;       // > 0 means it is chasing you

    Senior(Enemy* e, Type t, int y, int mp)
        : body(e), tile(t), year(y), maxPatience(mp), patience(0)
    {
    }
};

template <size_t N>
void spawn2nd(vector<Senior>& s, const int (&pts)[N][2])
{
    for (auto& p : pts)
        s.emplace_back(new SecondYear(p[0], p[1]), Type::ENEMY_2ND, 2, PATIENCE_2ND);
}

template <size_t N>
void spawn3rd(vector<Senior>& s, const int (&pts)[N][2])
{
    for (auto& p : pts)
        s.emplace_back(new ThirdYear(p[0], p[1]), Type::ENEMY_3RD, 3, PATIENCE_3RD);
}

template <size_t N>
void spawn4th(vector<Senior>& s, const int (&pts)[N][2])
{
    for (auto& p : pts)
        s.emplace_back(new FourthYear(p[0], p[1]), Type::ENEMY_4TH, 4, PATIENCE_4TH);
}

// =====================================================================
//  LEVEL 1: THE BEGINNING
//  Open rooms, three sleepy 2nd-years, two safe zones, one risk tile
// =====================================================================
void buildLevel1(Maps& m, vector<Senior>& seniors)
{
    baseMap(m);

    vLine(m, 5, 1, 6);
    hLine(m, 6, 5, 9);
    vLine(m, 9, 3, 6);
    hLine(m, 3, 12, 17);
    vLine(m, 12, 3, 8);
    hLine(m, 9, 2, 5);
    vLine(m, 15, 6, 11);
    hLine(m, 11, 5, 11);
    vLine(m, 8, 11, 15);
    hLine(m, 14, 11, 17);
    hLine(m, 16, 2, 6);
    vLine(m, 13, 14, 18);

    int tokens[][2] =
    {
        {1,8}, {2,15}, {4,2}, {7,13}, {8,18}, {10,10},
        {12,2}, {13,15}, {15,9}, {17,4}, {17,17}, {18,10}
    };
    int safe[][2]   = { {10,7}, {16,15} };
    int risk[][2]   = { {5,17} };
    int enemy2[][2] = { {5,7}, {9,14}, {13,5} };

    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);
    spawn2nd(seniors, enemy2);

    m.insert(Type::EXIT, 18, 18);
}

// =====================================================================
//  LEVEL 2: THE LABYRINTH
//  Winding lanes with pillars, six 2nd-years waiting in ambush
// =====================================================================
void buildLevel2(Maps& m, vector<Senior>& seniors)
{
    baseMap(m);

    // The long lanes (each wall leaves a gap at one end)
    hLine(m, 3, 1, 14);
    hLine(m, 3, 16, 18);
    hLine(m, 6, 3, 18);
    hLine(m, 9, 1, 15);
    hLine(m, 12, 3, 18);
    hLine(m, 15, 1, 14);
    hLine(m, 15, 16, 18);

    // Pillars inside the lanes
    int pillars[][2] =
    {
        {4,6}, {5,12}, {7,10}, {8,5}, {8,15}, {10,5},
        {11,13}, {13,8}, {14,14}, {2,12}, {17,10}
    };

    int tokens[][2] =
    {
        {1,17}, {2,2}, {4,17}, {5,2}, {7,2}, {8,17},
        {10,17}, {11,2}, {13,17}, {14,2}, {16,17}, {17,6}
    };
    int safe[][2]   = { {2,9}, {8,9}, {14,9} };
    int risk[][2]   = { {10,8} };
    int enemy2[][2] =
    {
        {2,14}, {5,9}, {8,6}, {11,10}, {14,5}, {17,12}
    };

    place(m, Type::WALL, pillars);
    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);
    spawn2nd(seniors, enemy2);

    m.insert(Type::EXIT, 18, 18);
}

// =====================================================================
//  LEVEL 3: THE TRAP
//  Long halls for the 3rd-years, a 4th-year guarding the exit.
//  Tip: the exit can only be reached by hopping between the two
//  safe zones next to the guard.
// =====================================================================
void buildLevel3(Maps& m, vector<Senior>& seniors)
{
    baseMap(m);

    rect(m, 3, 4, 3, 8);
    rect(m, 3, 4, 11, 17);

    rect(m, 7, 8, 1, 6);
    rect(m, 7, 8, 9, 14);
    rect(m, 7, 8, 17, 18);

    rect(m, 11, 12, 2, 5);
    rect(m, 11, 12, 8, 13);
    rect(m, 11, 12, 16, 18);

    rect(m, 15, 16, 3, 9);
    rect(m, 15, 16, 12, 17);

    // Closes the exit pocket so it can only be entered along the bottom row
    rect(m, 17, 17, 17, 18);

    int tokens[][2] =
    {
        {1,10}, {2,18}, {5,1}, {6,10}, {9,18}, {10,7},
        {13,1}, {14,9}, {14,17}, {17,3}, {18,11}
    };
    int safe[][2] =
    {
        {5,9}, {9,6}, {13,11}, {18,14}, {18,16}, {2,13}, {14,13}
    };
    int risk[][2]   = { {9,15} };
    int enemy2[][2] = { {10,13} };
    int enemy3[][2] = { {2,18}, {14,17} };
    int enemy4[][2] = { {17,16} };

    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);
    spawn2nd(seniors, enemy2);
    spawn3rd(seniors, enemy3);
    spawn4th(seniors, enemy4);

    m.insert(Type::EXIT, 18, 18);
}

// =====================================================================
//  LEVEL 4: THE FINAL RACE
//  Two rings around a central room, every kind of senior,
//  and the exit guard waiting in the bottom-right corner.
// =====================================================================
void buildLevel4(Maps& m, vector<Senior>& seniors)
{
    baseMap(m);

    // Outer ring (rows/cols 3 and 16) with four doorways
    hLine(m, 3, 3, 8);   hLine(m, 3, 11, 16);
    vLine(m, 16, 3, 8);  vLine(m, 16, 11, 16);
    hLine(m, 16, 3, 4);  hLine(m, 16, 7, 16);
    vLine(m, 3, 3, 11);  vLine(m, 3, 14, 16);

    // Inner ring (rows/cols 6 and 13) with four doorways
    hLine(m, 6, 6, 10);  hLine(m, 6, 13, 13);
    vLine(m, 13, 6, 6);  vLine(m, 13, 9, 13);
    hLine(m, 13, 6, 6);  hLine(m, 13, 9, 13);
    vLine(m, 6, 6, 9);   vLine(m, 6, 12, 13);

    // Closes the exit pocket so it can only be entered along the bottom row
    rect(m, 17, 17, 17, 18);

    int tokens[][2] =
    {
        {1,9}, {2,17}, {5,5}, {5,14}, {4,10}, {9,1}, {8,10},
        {11,8}, {10,14}, {15,5}, {15,14}, {17,3}, {12,9}
    };
    int safe[][2] =
    {
        {2,10}, {10,2}, {9,9}, {15,10}, {5,12}, {18,14}, {18,16}, {14,3}
    };
    int risk[][2]   = { {10,10} };
    int enemy2[][2] = { {5,9}, {14,6}, {2,16} };
    int enemy3[][2] = { {9,2} };
    int enemy4[][2] = { {17,16} };

    place(m, Type::TOKEN, tokens);
    place(m, Type::SAFE_ZONE, safe);
    place(m, Type::RISK_ZONE, risk);
    spawn2nd(seniors, enemy2);
    spawn3rd(seniors, enemy3);
    spawn4th(seniors, enemy4);

    m.insert(Type::EXIT, 18, 18);
}

void buildLevel(int level, Maps& m, vector<Senior>& seniors)
{
    switch (level)
    {
        case 0:  buildLevel1(m, seniors); break;
        case 1:  buildLevel2(m, seniors); break;
        case 2:  buildLevel3(m, seniors); break;
        default: buildLevel4(m, seniors); break;
    }
}

// =====================================================================
//  Game logic helpers
// =====================================================================

// Walls between a senior and the player on the same row/column block sight
bool lineClear(const Maps& m, int er, int ec, int pr, int pc)
{
    if (er == pr)
    {
        for (int c = min(ec, pc) + 1; c < max(ec, pc); c++)
            if (m.getType(er, c) == Type::WALL)
                return false;
    }
    else if (ec == pc)
    {
        for (int r = min(er, pr) + 1; r < max(er, pr); r++)
            if (m.getType(r, ec) == Type::WALL)
                return false;
    }

    return true;
}

// Returns the year of a senior standing on the player, or 0
int catcherYear(const vector<Senior>& seniors, int pr, int pc)
{
    for (const auto& s : seniors)
        if (s.body->getX() == pr && s.body->getY() == pc)
            return s.year;

    return 0;
}

bool anyChasing(const vector<Senior>& seniors)
{
    for (const auto& s : seniors)
        if (s.patience > 0)
            return true;

    return false;
}

string yearName(int year)
{
    if (year == 2) return "2nd-year";
    if (year == 3) return "3rd-year";
    return "4th-year";
}

void drawScreen(const Maps& gameMap, const vector<Senior>& seniors,
                const Player& player, int level, int lives, int score,
                const string& message)
{
    cout << "\033[2J\033[H";    // clear the screen

    cout << "====== LEVEL " << level + 1 << ": "
         << LEVEL_NAMES[level] << " ======\n";

    // Draw the seniors on a copy so the real map stays untouched
    Maps view = gameMap;
    for (const auto& s : seniors)
        view.insert(s.tile, s.body->getX(), s.body->getY());

    view.print(player.getX(), player.getY());

    cout << "\nLives: " << lives
         << "   Score: " << score
         << "   Tokens left: " << gameMap.countTokens() << "\n";

    if (anyChasing(seniors))
        cout << "!! A senior is chasing you - find an S tile !!\n";

    if (!message.empty())
        cout << message << "\n";

}

// Wait for Enter after a "cin >> word" read (skips the rest of that line)
void waitForEnter(const string& prompt)
{
    cout << prompt;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string line;
    getline(cin, line);
}

enum class Outcome
{
    CLEARED,
    GAME_OVER,
    QUIT
};

Outcome playLevel(int level, int& lives, int& score)
{
    while (true)    // one pass = one attempt at this level
    {
        Maps gameMap(MAP_SIZE);
        vector<Senior> seniors;
        buildLevel(level, gameMap, seniors);

        Player player(START_ROW, START_COL);

        int levelScore = 0;
        int caughtBy = 0;
        string message = "Collect every token, then reach E.";

        while (caughtBy == 0)
        {
            drawScreen(gameMap, seniors, player, level, lives,
                       score + levelScore, message);

            cout << "Command (shamne/pichone/upore/niche, or d/a/w/s, 'exit' to quit): ";

            string command;
            if (!(cin >> command))
                return Outcome::QUIT;

            bool moved = false;

            if (command == "shamne" || command == "d")
                moved = player.shamne(gameMap);
            else if (command == "pichone" || command == "a")
                moved = player.pichone(gameMap);
            else if (command == "upore" || command == "w")
                moved = player.upore(gameMap);
            else if (command == "niche" || command == "s")
                moved = player.niche(gameMap);
            else if (command == "exit")
                return Outcome::QUIT;
            else
            {
                message = "Invalid command!";
                continue;
            }

            if (!moved)
            {
                message = "You cannot move there!";
                continue;
            }

            message = "";

            int pr = player.getX();
            int pc = player.getY();
            Type here = gameMap.getType(pr, pc);

            // --- What is on this tile? ---
            if (here == Type::TOKEN)
            {
                gameMap.remove(pr, pc);
                levelScore += TOKEN_POINTS;
                message = "Token collected! +" + to_string(TOKEN_POINTS);
            }
            else if (here == Type::RISK_ZONE)
            {
                gameMap.remove(pr, pc);
                levelScore += RISK_POINTS;
                message = "Risky! +" + to_string(RISK_POINTS)
                        + " but every 2nd-year heard you!";

                for (auto& s : seniors)
                    if (s.year == 2)
                        s.patience = s.maxPatience;
            }
            else if (here == Type::EXIT)
            {
                if (gameMap.countTokens() == 0)
                {
                    score += levelScore;
                    drawScreen(gameMap, seniors, player, level, lives,
                               score, "Level complete!");
                    return Outcome::CLEARED;
                }

                message = "Collect all tokens before reaching the exit!";
            }

            bool onSafe = (here == Type::SAFE_ZONE);

            // Walking into a senior is fatal (unless you are on an S tile)
            if (!onSafe)
                caughtBy = catcherYear(seniors, pr, pc);

            if (caughtBy != 0)
                break;

            // --- Seniors' turn ---
            if (onSafe)
            {
                bool wasChased = anyChasing(seniors);

                for (auto& s : seniors)
                    s.patience = 0;

                if (wasChased)
                    message += " Safe zone! The seniors lost interest.";
            }
            else
            {
                // 1. Seniors that are already chasing move toward you
                for (auto& s : seniors)
                {
                    if (s.patience > 0)
                    {
                        s.body->move(gameMap, pr, pc);
                        s.patience--;

                        if (s.body->getX() == pr && s.body->getY() == pc)
                        {
                            caughtBy = s.year;
                            break;
                        }
                    }
                }

                // 2. Seniors that can see you start chasing next turn
                if (caughtBy == 0)
                {
                    int noticedBy = 0;

                    for (auto& s : seniors)
                    {
                        int sx = s.body->getX();
                        int sy = s.body->getY();

                        if (s.body->detect(gameMap, pr, pc) &&
                            lineClear(gameMap, sx, sy, pr, pc))
                        {
                            if (s.patience == 0)
                                noticedBy = s.year;

                            s.patience = s.maxPatience;
                        }
                    }

                    if (noticedBy != 0)
                        message += " A " + yearName(noticedBy) + " noticed you!";
                }
            }
        }

        // --- Caught ---
        lives--;

        drawScreen(gameMap, seniors, player, level, lives,
                   score + levelScore,
                   "A " + yearName(caughtBy) + " caught you!");

        if (lives <= 0)
        {
            waitForEnter("\nPress Enter...");
            return Outcome::GAME_OVER;
        }

        waitForEnter("\nPress Enter to retry this level...");
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    cout << "\n=== SENIOR ESCAPE ===\n\n";
    cout << "Collect every token, then reach the exit (E).\n";
    cout << "Seniors notice you, then chase you. Stand on an S tile to shake them off.\n";
    cout << "L tiles give a big reward but wake every 2nd-year.\n";
    cout << "You have " << MAX_LIVES << " lives.\n\n";
    cout << "Press Enter to start...";

    string line;
    getline(cin, line);

    int lives = MAX_LIVES;
    int score = 0;

    for (int level = 2; level < LEVEL_COUNT; level++)
    {
        Outcome result = playLevel(level, lives, score);

        if (result == Outcome::QUIT)
            return 0;

        if (result == Outcome::GAME_OVER)
        {
            cout << "\n********************************\n";
            cout << "           GAME OVER            \n";
            cout << "        Final score: " << score << "\n";
            cout << "********************************\n";
            return 0;
        }

        if (level < LEVEL_COUNT - 1)
        {
            cout << "\nLevel " << level + 1 << " cleared!";
            waitForEnter(" Press Enter for the next level...");
        }
    }

    cout << "\n********************************\n";
    cout << "       YOU WON HOICHOI GOLI!     \n";
    cout << "      ALL " << LEVEL_COUNT << " LEVELS COMPLETED!   \n";
    cout << "        Final score: " << score << "\n";
    cout << "********************************\n";

    return 0;
}