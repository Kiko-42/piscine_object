#ifndef TOOL_HPP
#define TOOL_HPP

#include <stddef.h>
#include <iostream>

class Worker;

class Tool
{
    friend class Worker;

public:
    Tool(): numberOfUses(0), user(NULL) {
        std::cout << "Tool: called constructor" << std::endl;
    };
    virtual ~Tool(){
        std::cout << "Tool: called destructor" << std::endl;
    };

    virtual void use() = 0;

protected:
    size_t numberOfUses;

private:
    Worker *user;
};

#endif
