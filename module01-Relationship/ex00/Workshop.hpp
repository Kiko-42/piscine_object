#ifndef WORKSHOP_HPP
#define WORKSHOP_HPP

#include "Worker.hpp"
#include <set>

typedef std::set<Worker *> Workers;

class Workshop
{
public:
    Workshop();
    ~Workshop();

    void registerWorker(Worker &worker);
    void releaseWorker(Worker &worker);
    void executeWorkDay();
private:
    Workers workers;
};

#endif
