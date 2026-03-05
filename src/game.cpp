#include "../include/game.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
NewVegas::NewVegas(std::string n, int h, int a, int d, int e, int c)
{
    name = n;
    stats[HP] = h;
    stats[ATTACK] = a;
    stats[DEFENSE] = d;
    stats[EVASION] = e;
    stats[CRIT] = c;
}
// Tiers of Enemy Healths
const int enemyCommonHealth = 25;
const int enemyRareHealth = 50;
const int enemyBossHealth = 100;

// The Library (Array of Structs)
enemyTemplate enemyLibrary[] = {
    {"Bloatfly", enemyCommonHealth},
    {"Radscorpion", enemyCommonHealth},
    {"Deathclaw", enemyBossHealth},
    {"Cazador", enemyRareHealth},
    {"Legion Centurion", enemyBossHealth},
    {"NCR Ranger", enemyBossHealth},
    {"Powder Ganger", enemyCommonHealth}};
// Can be used like this EnemyTemplate* templatePtr = &enemyLibrary[2]; NewVegas *enemy = new NewVegas(templatePtr->name, templatePtr->health, 15, 5, 0, 5); std::cout << "A wild " << enemy->name << " approaches!" << std::endl; battle(player, enemy); delete player; delete enemy;//

const int LIBRARY_SIZE = sizeof(enemyLibrary) / sizeof(enemyLibrary[0]);
void NewVegas::receiveDamage(int amount)
{
    stats[HP] -= amount;
    if (stats[HP] < 0)
    {
        stats[HP] = 0;
    }
    std::cout << name << " took " << amount << " damage." << std::endl;
}

bool NewVegas::isAlive()
{
    return stats[HP] > 0;
}

NewVegas *createPlayer()
{
    std::string n;
    int strengthStat, perceptionStat, enduranceStat, charismaStat, intelligenceStat, agilityStat, luckStat;

    std::cout << "Doc Mitchell: What's your name? ";
    std::getline(std::cin, n);

    // --- STRENGTH (ATTACK) ---
    std::cout << "Strength 1-10: ";
    while (true)
    {
        std::string input;
        std::getline(std::cin, input);
        std::stringstream ss(input);
        std::cout << "Doc Mitchelle: Well I've seen stronger, but you should be skim by just fine like that." << std::endl;
        if (ss >> strengthStat && strengthStat >= 1 && strengthStat <= 10)
            break;
        std::cout << "Doc Mitchelle: That don't make a lick of sense. I know you got shot in the head but try to think a bit this time.";
    }

    // --- ENDURANCE (DEFENSE) ---
    std::cout << "Doc Mitchell: Endurance: 1-10: ";
    while (true)
    {
        std::string input;
        std::getline(std::cin, input);
        std::stringstream ss(input);
        if (ss >> enduranceStat && enduranceStat >= 1 && enduranceStat <= 10)
        {
            std::cout << "Doc Mitchell: Think you're pretty tough, huh? Well always good to have that level of confidence." << std::endl;
            break;
        }
        std::cout << "Endurance 1-10: ";
    }

    // --- AGILITY (EVASION) ---
    std::cout << "Agility: 1-10: ";
    while (true)
    {
        std::string input;
        std::getline(std::cin, input);
        std::stringstream ss(input);
        if (ss >> agilityStat && agilityStat >= 1 && agilityStat <= 10)
        {
            std::cout << "Doc Mitchell: You're just itching to get back out into the world aren't you." << std::endl;
            break;
        }
        std::cout << "Agility 1-10: ";
    }

    // --- LUCK (CRIT) ---
    std::cout << "Luck: 1-10: ";
    while (true)
    {
        std::string input;
        std::getline(std::cin, input);
        std::stringstream ss(input);
        if (ss >> luckStat && luckStat >= 1 && luckStat <= 10)
        {
            std::cout << "Doc Mitchell: Well, you're lucky to be alive at all I guess..." << std::endl;
            break;
        }
        std::cout << "Luck 1-10: ";
    }

    // Capture the other stats (Perception, Charisma, Intel) as needed...
    // Mapping them to your NewVegas object:
    // HP: 100, Attack: Strength*2, Defense: Endurance, Evasion: Agility, Crit: Luck
    return new NewVegas(n, 100, strengthStat * 2, enduranceStat, agilityStat, luckStat);
}

// critical attack system//
double calculateCritChance(int luck)
{
    double baseCritChance = 0;
    double critChance = baseCritChance + (luck * 0.01);

    // Cap critical hit chance at 10%
    if (critChance > 0.1)
    {
        critChance = 0.1;
    }
    return critChance;
}

// Battle Function Code//
void battle(NewVegas *player, NewVegas *enemy)
{
    std::cout << "--- BATTLE START ---" << std::endl;
    std::srand(std::time(0));

    while (player->isAlive() && enemy->isAlive())
    {
        double chance = calculateCritChance(player->stats[CRIT]);
        double roll = (double)std::rand() / RAND_MAX;

        // Player attacks
        int dmgToEnemy = player->stats[ATTACK] - (enemy->stats[DEFENSE] / 2);
        if (roll < chance)
        {
            dmgToEnemy *= 2;
            std::cout << "CRITICAL HIT! ";
        }
        if (dmgToEnemy < 1)
            dmgToEnemy = 1;

        std::cout << player->name << " attacks." << std::endl;
        enemy->receiveDamage(dmgToEnemy);

        if (!enemy->isAlive())
        {
            std::cout << enemy->name << " has been killed." << std::endl;
            break;
        }

        // Enemy attacks
        int dmgToPlayer = enemy->stats[ATTACK] - (player->stats[DEFENSE] / 2);
        if (dmgToPlayer < 1)
            dmgToPlayer = 1;

        std::cout << enemy->name << " attacks you." << std::endl;
        player->receiveDamage(dmgToPlayer);

        if (!player->isAlive())
        {
            std::cout << "You have fallen to the Mojave Wasteland..." << std::endl;
        }
        std::cout << "--------------------" << std::endl;
    }
}