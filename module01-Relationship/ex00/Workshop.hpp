#ifndef WORKSHOP_HPP
#define WORKSHOP_HPP

#include <cstddef>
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
    size_t countWorkers() const;
private:
    Workers workers;
    Workshop(const Workshop&);
    Workshop& operator=(const Workshop&);
};

#endif
