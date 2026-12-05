#ifndef WORKSHOP_HPP
#define WORKSHOP_HPP

#include <set>

class Worker;
typedef std::set<Worker *> Workers;

class Workshop
{
public:
    Workshop();
    ~Workshop();

    void registerWorker(Worker &worker);
    void releaseWorker(Worker &worker);
    void executeWorkDay();
    bool hasWorker(Worker &worker) const;
private:
    Workers workers;
};

#endif
