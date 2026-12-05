#ifndef WORKER_HPP
#define WORKER_HPP

#include "Workshop.hpp"
#include "Tool.hpp"
#include <vector>
#include <set>

typedef std::vector<Tool *> Tools;
typedef std::set<Workshop *> Workshops;

class Worker
{
friend void Workshop::registerWorker(Worker &worker);
friend void Workshop::releaseWorker(Worker &worker);
public:
    Worker();
    ~Worker();

    void use(Tool &tool);
    void giveTool(Tool &tool);
    void removeTool(Tool &tool);
    void work();
    bool worksAt(Workshop &workshop) const;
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

