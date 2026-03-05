#ifndef game_hpp
#define game_hpp
#include <string>

enum StatIndex
{
    HP,
    ATTACK,
    DEFENSE,
    EVASION,
    CRIT,
    COUNT
};

class NewVegas
{
public:
    std::string name;
    int stats[COUNT]; // Array holding all 6 stats

    NewVegas(std::string n, int h, int a, int d, int e, int c);

    void receiveDamage(int amount);
    bool isAlive();
};
struct enemyTemplate
{
    std::string name;
    int health;
};

// Luck Declaration//
double calculateCritChance(int luck);

// Enemy Healths Template Declaration//
extern enemyTemplate enemyLibrary[];
extern const int LIBRARY_SIZE;
// This declares the battle and create player functions in the header file//
void battle(NewVegas *player, NewVegas *enemy);
NewVegas *createPlayer();

#endif
