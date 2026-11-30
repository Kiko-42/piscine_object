#include "Worker.hpp"
#include <algorithm>
#include <stdexcept>

void Worker::use(Tool &tool)
{
    if (tool.user != this)
    {
        throw std::runtime_error("This user can't use the tool because the user don't have the tool.このユーザーは指定したtoolを保持していないtoolを保持していないため、使用できない");
    }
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

