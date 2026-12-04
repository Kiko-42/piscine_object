#ifndef WORKSHOP_HPP
#define WORKSHOP_HPP

#include <set>

class Worker;
typedef std::set<Worker *> Workers;

class Workshop
{
public:
    static void runTestWorkshop();
private:
    static void testRegisterWorker(); //registerしてWorkshop.workers.sizeとWorker.workshops.sizeが1になることを確認
    static void testRegisterWorkerAlreadyExist(); //2回registerしても例外が出ず上と同じ結果になることを確認 (これはregisterWokrkerではなくset.insertの責務な気がするが、unit testで検証スべきなのか？考え方がわからないぞ。registerWorkerのの目的としてはsizeを1のまま何も変えないことなので、まあいれても良さそうか？)
    static void testReleaseWorker();// registerしてreleaseしてWorkshop.workers.sizeとWorker.workshops.sizeが0になることを確認
    static void testReleaseWorkerNotExist(); //registerしていないworkerをreleaseして例外が出ることを確認
    static void executeWorkDay();//これは何をcheckすればいいんだろうか n回(workshopに属するworker数分)ループすることか？
};

#endif
