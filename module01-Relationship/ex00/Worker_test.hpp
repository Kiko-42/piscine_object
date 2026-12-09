#ifndef WORKER_TEST_HPP
#define WORKER_TEST_HPP

#include "Tool.hpp"
#include <ostream>
#include <vector>

extern std::ostream testOut;

typedef std::vector<Tool *> Tools;

class Worker_test
{
public:
    static void runWorkerTest();

private:
    static void testUse();
    static void testUseNotOwn();
    static void testGiveTool();
    static void testRemoveTool();
    static void testDestructor();
    static void testWorkerDestroyedFirst();
};

#endif

