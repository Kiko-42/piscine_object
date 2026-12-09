#include "Worker_test.hpp"
#include "Hammer.hpp"
#include "Shovel.hpp"
#include "Worker.hpp"
#include <algorithm>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>

static void check(bool ok, const char *name)
{
    std::cout << (ok ? "[OK] " : "[NG] ") << name << std::endl;
}

static bool throwsOnUse(Worker &w, Tool &t)
{
    std::ostringstream sink;
    std::streambuf *stdoutBuf = std::cout.rdbuf();  // 今の書き込み先（端末）を覚えておく
    std::cout.rdbuf(sink.rdbuf()); // 書き込み先を sink に替える
    bool isThrown = false;
    try {
        w.use(t);
    } catch (const std::exception &) {
        isThrown = true;
    }
    std::cout.rdbuf(stdoutBuf);
    return isThrown;
}

static bool throwsOnRemove(Worker &w, Tool &t)
{
    try {
        w.removeTool(t);
    } catch (const std::exception &) {
        return true;
    }
    return false;
}

void Worker_test::runWorkerTest()
{
    testUse();
    testUseNotOwn();
    testGiveTool();
    testRemoveTool();
    testDestructor();
    testWorkerDestroyedFirst();
}

void Worker_test::testUse()
{
    Worker a;
    Shovel s;
    Hammer h;

    a.giveTool(s);
    a.giveTool(h);
    check(!throwsOnUse(a, s), "use: 持ち主は shovel を使える");
    check(!throwsOnUse(a, h), "use: 持ち主は hammer も使える");
    check(!throwsOnUse(a, s), "use: 2 回目も使える");
}

void Worker_test::testUseNotOwn()
{
    Worker a, b;
    Shovel s;

    check(throwsOnUse(a, s), "use: 誰も持っていない道具は使えない");
    a.giveTool(s);
    check(throwsOnUse(b, s), "use: 持ち主でない Worker は使えない");
}

void Worker_test::testGiveTool()
{
    Worker a, b;
    Shovel s;
    Hammer h;

    a.giveTool(s);
    a.giveTool(h);
    b.giveTool(s);
    check(throwsOnUse(a, s), "give: 前の持ち主は使えなくなる");
    check(!throwsOnUse(b, s), "give: 新しい持ち主は使える");
    check(!throwsOnUse(a, h), "give: 渡していない道具は前の持ち主に残る");
}

void Worker_test::testRemoveTool()
{
    Worker a, b;
    Shovel s;

    check(throwsOnRemove(a, s), "remove: 誰も持っていない道具は取り上げられない");
    a.giveTool(s);
    check(throwsOnRemove(b, s), "remove: 持ち主でない Worker からは取り上げられない");
    check(!throwsOnUse(a, s), "remove: 失敗した remove のあとも持ち主は使える");
    check(!throwsOnRemove(a, s), "remove: 持ち主からは取り上げられる");
    check(throwsOnUse(a, s), "remove: 取り上げたあとは使えない");
    check(throwsOnRemove(a, s), "remove: 2 回目の remove は例外");
}

void Worker_test::testDestructor()
{
    Shovel s;
    Hammer h;
    Worker *a = new Worker();

    a->giveTool(s);
    a->giveTool(h);
    delete a;

    Worker b;
    check(throwsOnUse(b, s), "destructor: 破棄後、道具は誰のものでもない");
    b.giveTool(s);
    b.giveTool(h);
    check(!throwsOnUse(b, s), "destructor: 破棄された Worker の shovel を別の Worker に渡せる");
    check(!throwsOnUse(b, h), "destructor: 破棄された Worker の hammer も渡せる");
}

static int countLinesOfWorkDay(Workshop &workshop)
{
    std::ostringstream sink;
    std::streambuf *stdoutBuf = std::cout.rdbuf();  // 今の書き込み先（端末）を覚えておく
    std::cout.rdbuf(sink.rdbuf()); // 書き込み先を sink に替える
    try {
        workshop.executeWorkDay();
    } catch (const std::exception &) {
    }
    std::cout.rdbuf(stdoutBuf); // 端末に戻す
    std::string out = sink.str();
    return static_cast<int>(std::count(out.begin(), out.end(), '\n'));
}

void Worker_test::testWorkerDestroyedFirst()
{
    Workshop shop;
    {
        Worker a;

        shop.registerWorker(a);
    }
    check(countLinesOfWorkDay(shop) == 0, "~Worker: Workerオブジェクトが破棄されたらworkshopのリストからも破棄される");
}
