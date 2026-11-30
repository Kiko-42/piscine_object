#include "Shovel.hpp"
#include "Worker.hpp"
#include <iostream>

int main()
{
    Worker a, b;
    Shovel s;

    a.giveTool(s);
    a.use(s);
    a.removeTool(s);
    std::cout << "1: a から取り上げた" << std::endl;
}
