
#include "Shovel.hpp"
#include <iostream>

void Shovel::use()
{
    numberOfUses++;
    std::cout << "Shovel used" << std::endl;
}

