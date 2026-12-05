#ifndef WORKSHOP_TEST_HPP
#define WORKSHOP_TEST_HPP

class Workshop_test
{
public:
    static void runTestWorkshop();
private:
    static void testRegisterWorker(); //registerしてWorkshop.workers.sizeとWorker.workshops.sizeが1になることを確認
    static void testRegisterWorkerAlreadyExist(); //2回registerしても例外が出ず上と同じ結果になることを確認
    static void testReleaseWorker();// registerしてreleaseしてWorkshop.workers.sizeとWorker.workshops.sizeが0になることを確認
    static void testReleaseWorkerNotExist(); //registerしていないworkerをreleaseして例外が出ることを確認
    static void testExecuteWorkDay();//work()の標準出力の個数がworkersのsizeになること
    static void testExecuteWorkDayNoWorkers();//work()結果の標準出力が0件になること
};

#endif
