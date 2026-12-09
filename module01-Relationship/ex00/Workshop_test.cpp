#include "Workshop_test.hpp"
#include "Worker.hpp"
#include "Workshop.hpp"
#include <exception>

static void check(bool ok, const char *name)
{
    testOut << (ok ? "[OK] " : "[NG] ") << name << std::endl;
}

static bool throwsOnRelease(Workshop &shop, Worker &w)
{
    try {
        shop.releaseWorker(w);
    } catch (const std::exception &) {
        return true;
    }
    return false;
}

void Workshop_test::runTestWorkshop()
{
    testRegisterWorker();
    testRegisterWorkerAlreadyExist();
    testReleaseWorker();
    testReleaseWorkerNotExist();
    testExecuteWorkDay();
    testExecuteWorkDayNoWorkers();
    testWorkshopDestroyedFirst();
}

void Workshop_test::testRegisterWorker()
{
    Workshop shop;
    Worker a;

    shop.registerWorker(a);
    check(shop.hasWorker(a), "register: workshop が worker を持つ");
    check(a.worksAt(shop), "register: worker が workshop に属する");
}

void Workshop_test::testRegisterWorkerAlreadyExist()
{
    Workshop shop;
    Worker a;
    bool isThrown = false;

    shop.registerWorker(a);
    try {
        shop.registerWorker(a);
    } catch (const std::exception &) {
        isThrown = true;
    }
    check(!isThrown, "register 2 回: 例外が出ない");
    check(shop.hasWorker(a), "register 2 回: workshop が worker を持つ");
    check(a.worksAt(shop), "register 2 回: worker が workshop に属する");
    check(shop.countWorkers() == 1, "register 2 回: 登録は 1 人分だけ");
}

void Workshop_test::testReleaseWorker()
{
    Workshop shop;
    Worker a;

    shop.registerWorker(a);
    shop.releaseWorker(a);
    check(!shop.hasWorker(a), "release: workshop から worker が消える");
    check(!a.worksAt(shop), "release: worker が workshop に属さなくなる");
}

void Workshop_test::testReleaseWorkerNotExist()
{
    Workshop shop;
    Worker a;

    check(throwsOnRelease(shop, a), "release: 登録していない worker は例外");
}

void Workshop_test::testExecuteWorkDay()
{
    Workshop shop;
    Worker a, b, c;

    shop.registerWorker(a);
    shop.registerWorker(b);
    shop.registerWorker(c);
    shop.executeWorkDay();
    check(a.getExp() == 1, "executeWorkDay: 1 人目が 1 回働く");
    check(b.getExp() == 1, "executeWorkDay: 2 人目が 1 回働く");
    check(c.getExp() == 1, "executeWorkDay: 3 人目が 1 回働く");
}

void Workshop_test::testExecuteWorkDayNoWorkers()
{
    Workshop shop;
    bool isThrown = false;

    try {
        shop.executeWorkDay();
    } catch (const std::exception &) {
        isThrown = true;
    }
    check(isThrown, "executeWorkDay: 0 人なら例外");
}

void Workshop_test::testWorkshopDestroyedFirst()
{
    Worker a;
    bool isThrown = false;
    {
        Workshop shop;

        shop.registerWorker(a);
    }
    try {
        a.work();
    } catch (const std::exception &) {
        isThrown = true;
    }

    check(isThrown, "~Workshop: 先に破棄された workshop に worker は属さない");
}

