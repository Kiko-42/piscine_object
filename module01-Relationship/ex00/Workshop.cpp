#include "Worker.hpp"
#include "Workshop.hpp"
#include <iostream>
#include <stdexcept>


Workshop::Workshop() {
    std::cout << "Workshop: called constructor" << std::endl;
}

Workshop::~Workshop()
{
    std::cout << "Workshop: called destructor" << std::endl;
    while (!workers.empty())
    {
        releaseWorker(**workers.begin());
    }
}

void Workshop::registerWorker(Worker &worker)
{
    std::cout << "Workshop: called registerWorker()" << std::endl;
    workers.insert(&worker);
    worker.workshops.insert(this);
}

void Workshop::releaseWorker(Worker &worker)
{
    std::cout << "Workshop: called releaseWorker()" << std::endl;
    if (!workers.erase(&worker))
    {
        throw std::runtime_error("This worker hasn't been belong to this workshop."); //TODO:英語自信ない
    }
    worker.workshops.erase(this);
}

void Workshop::executeWorkDay()
{
    std::cout << "Workshop: called executeWorkDay()" << std::endl;
    if (workers.empty())
    {
        throw std::runtime_error("This workshop hasn't workers"); //TODO: 英語自信ない
    }

    for (Workers::const_iterator it=workers.begin();it!=workers.end();it++)
    {
        (*it)->work();
    }
}


bool Workshop::hasWorker(Worker &worker) const
{
    return workers.count(&worker) != 0;
}

size_t Workshop::countWorkers() const
{
    return workers.size();
}
