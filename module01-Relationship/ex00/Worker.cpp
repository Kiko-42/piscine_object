#include "Worker.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>


Worker::Worker(): coordonnee(), stat(){};

Worker::~Worker()
{
    for (Tools::iterator it=tools.begin();it!=tools.end();it++)
    {
        (*it)->user = NULL;
    }
    while (!workshops.empty())
    {
        ((*workshops.begin())->releaseWorker(*this));
    }
};

void Worker::use(Tool &tool)
{
    if (tool.user != this)
    {
        throw std::runtime_error("This user can't use the tool because the user don't have the tool.このユーザーは指定したtoolを保持していないため、使用できない");
    }
    std::cout << "Worker usies tool[" << &tool << "]" << std::endl;
    tool.use();
}

void Worker::giveTool(Tool &tool)
{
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
    if (tool.user != this)
    {
        throw std::runtime_error("This user don't have the tool.このユーザーは指定したtoolを保持していない");
    }
    tools.erase(std::remove(tools.begin(), tools.end(), &tool), tools.end());
    tool.user = NULL;
}

void Worker::work()
{
    if (workshops.empty()) //TODO: この関数はworkshopsからしか呼ばれないのにこのチェックをするのは不自然じゃないか？やるとしたらvoid work(Workshop &workshop)とかにして、if (workshops.)
    {
        throw std::runtime_error("This worker doesn't belong a Workshop"); //TODO: 英語自信ない
    }
    std::cout << "Working..." << std::endl; //TODO: Logとして出力したときに　誰が働いているか　を見れた方が絶対に良さそうだけど、nemeメンバをWorkerに持たせていいだろうか(constructorの必須引数にし、workerのcopyは禁止する)
}

bool Worker::worksAt(Workshop &workshop) const
{
    return workshops.count(&workshop) != 0;
}

