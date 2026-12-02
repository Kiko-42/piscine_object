#ifndef WORKER_HPP
#define WORKER_HPP

#include "Tool.hpp"
#include <vector>
#include <set>

class Workshop;

typedef std::vector<Tool *> Tools;
typedef std::set<Workshop *> Workshops;

class Worker
{
public:
    Worker();
    ~Worker();

    void use(Tool &tool);
    void giveTool(Tool &tool);
    void removeTool(Tool &tool);
    void work();
private:
    struct Position
    {
        int x, y, z;
    };
    struct Statistic
    {
        int level;
        int exp;
    };

    Position coordonnee;
    Statistic stat;

    Tools tools;
    Workshops workshops;
};

#endif

