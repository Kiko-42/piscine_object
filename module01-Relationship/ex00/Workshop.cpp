#include "Worker.hpp"
#include "Workshop.hpp"
#include <stdexcept>


Workshop::Workshop() {};

Workshop::~Workshop()
{
    while (!workers.empty())
    {
        releaseWorker(**workers.begin());
    }
};

void Workshop::registerWorker(Worker &worker)
{
    workers.insert(&worker);
    worker.workshops.insert(this);
}

void Workshop::releaseWorker(Worker &worker)
{
    if (!workers.erase(&worker))
    {
        throw std::runtime_error("This worker hasn't been belong to this workshop."); //TODO:英語自信ない
    }
    worker.workshops.erase(this);
}

void Workshop::executeWorkDay()
{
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

