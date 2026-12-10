#include "Worker.hpp"
#include "Tool.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>


Worker::Worker(): coordonnee(), stat(){
    std::cout << "Worker: called constructor" << std::endl;
}

Worker::~Worker()
{
    std::cout << "Worker: called destructor" << std::endl;
    for (Tools::iterator it=tools.begin();it!=tools.end();it++)
    {
        (*it)->user = NULL;
    }
    while (!workshops.empty())
    {
        ((*workshops.begin())->releaseWorker(*this));
    }
}

void Worker::use(Tool &tool)
{
    std::cout << "Worker: called use()" << std::endl;
    if (tool.user != this)
    {
        throw std::runtime_error("This worker cannot use a tool they do not have.");
    }
    std::cout << "Worker uses tool[" << &tool << "]" << std::endl;
    tool.use();
}

void Worker::giveTool(Tool &tool)
{
    std::cout << "Worker: called giveTool()" << std::endl;
    Worker *prev_user = tool.user;
    if (prev_user)
    {
        prev_user->removeTool(tool);
    }
    tools.push_back(&tool);
    tool.user = this;
}

void Worker::removeTool(Tool &tool)
{
    std::cout << "Worker: called removeTool()" << std::endl;
    if (tool.user != this)
    {
        throw std::runtime_error("This worker does not have the tool.");
    }
    tools.erase(std::remove(tools.begin(), tools.end(), &tool), tools.end());
    tool.user = NULL;
}

void Worker::work()
{
    std::cout << "Worker: called work()" << std::endl;
    if (workshops.empty())
    {
        throw std::runtime_error("This worker is not registered in any workshop.");
    }
    stat.exp++;
    std::cout << "Working..." << std::endl;
}

bool Worker::worksAt(Workshop &workshop) const
{
    return workshops.count(&workshop) != 0;
}

int Worker::getExp() const
{
    return stat.exp;
}

size_t Worker::countTools() const
{
    return tools.size();
}
