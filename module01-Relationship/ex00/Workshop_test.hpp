#ifndef WORKSHOP_TEST_HPP
#define WORKSHOP_TEST_HPP

#include <ostream>

extern std::ostream testOut;

class Workshop_test
{
public:
    static void runTestWorkshop();
private:
    static void testRegisterWorker();
    static void testRegisterWorkerAlreadyExist();
    static void testReleaseWorker();
    static void testReleaseWorkerNotExist();
    static void testRegisterMultipleWorkshops();
    static void testExecuteWorkDay();
    static void testExecuteWorkDayNoWorkers();
    static void testWorkshopDestroyedFirst();
};

#endif
