#ifndef WORKER_HPP
#define WORKER_HPP

#include "Workshop.hpp"
#include <iostream>
#include <vector>
#include <set>

class Tool;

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
    int getExp() const;
    size_t countTools() const;
private:
    Worker(const Worker&);
    Worker& operator=(const Worker&);

    struct Position
    {
        Position(): x(0), y(0), z(0) {
            std::cout << "Position: called constructor" << std::endl;
        }
        ~Position(){
            std::cout << "Position: called destructor" << std::endl;
        }
        int x, y, z;
    };
    struct Statistic
    {
        Statistic(): level(0), exp(0) {
            std::cout << "Statistic: called constructor" << std::endl;
        }
        ~Statistic(){
            std::cout << "Statistic: called destructor" << std::endl;
        }
        int level;
        int exp;
    };

    Position coordonnee;
    Statistic stat;

    Tools tools;
    Workshops workshops;
};

#endif

