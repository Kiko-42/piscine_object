#include "Hammer.hpp"
#include <iostream>

void Hammer::use()
{
    numberOfUses++;
    std::cout << "Hammer used" << std::endl;
}

