#ifndef HAMMER_HPP
#define HAMMER_HPP

#include "Tool.hpp"
#include <iostream>

class Hammer: public Tool
{
public:
    Hammer()
    {
        std::cout << "Hammer: called constructor" << std::endl;
    }
    ~Hammer()
    {
        std::cout << "Hammer: called destructor" << std::endl;
    }

    void use()
    {
        std::cout << "Hammer: called use()" << std::endl;
        numberOfUses++;
    }

private:
    Hammer(const Hammer&);
    Hammer& operator=(const Hammer&);
};

#endif
