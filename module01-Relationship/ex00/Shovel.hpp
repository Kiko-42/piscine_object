#ifndef SHOVEL_HPP
#define SHOVEL_HPP

#include "Tool.hpp"
#include <iostream>

class Shovel: public Tool
{
public:
    Shovel()
    {
        std::cout << "Shovel: called constructor" << std::endl;
    }
    ~Shovel()
    {
        std::cout << "Shovel: called destructor" << std::endl;
    }

    void use()
    {
        std::cout << "Shovel: called use()" << std::endl;
        numberOfUses++;
    }

private:
    Shovel(const Shovel&);
    Shovel& operator=(const Shovel&);
};

#endif
