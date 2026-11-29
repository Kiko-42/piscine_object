#ifndef TOOL_HPP
#define TOOL_HPP

#include <stddef.h>

class Worker;

class Tool
{
    friend class Worker; // Worker::giveTool()がuserを書き換える
public:
    Tool(): numberOfUses(0), user(NULL){};
    virtual ~Tool(){};

    virtual void use() = 0;
protected:
    size_t numberOfUses;
private:
    Worker *user;
};

#endif
