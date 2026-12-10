#ifndef WORKER_TEST_HPP
#define WORKER_TEST_HPP

#include <ostream>

extern std::ostream testOut;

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
    static void testToolDestroyedFirst();
};

#endif

