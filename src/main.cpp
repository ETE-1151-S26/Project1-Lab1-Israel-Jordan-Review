#include "../include/game.hpp"
#include <iostream>

int main()
{
    NewVegas *player = createPlayer();

    NewVegas *enemy = new NewVegas("Radroach", 20, 5, 5, 0, 0);

    std::cout << "A wild " << enemy->name << " approaches..." << std::endl;

    battle(player, enemy);

    delete player;
    delete enemy;
    return 0;
}