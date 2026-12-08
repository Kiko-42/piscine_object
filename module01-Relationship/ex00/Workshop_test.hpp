#ifndef WORKSHOP_TEST_HPP
#define WORKSHOP_TEST_HPP

class Workshop_test
{
public:
    static void runTestWorkshop();
private:
    static void testRegisterWorker();
    static void testRegisterWorkerAlreadyExist();
    static void testReleaseWorker();
    static void testReleaseWorkerNotExist();
    static void testExecuteWorkDay();
    static void testExecuteWorkDayNoWorkers();
    static void testWorkshopDestroyedFirst();
};

#endif
