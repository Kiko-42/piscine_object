#include "Hammer.hpp"
#include "Shovel.hpp"
#include "Worker.hpp"
#include "Worker_test.hpp"
#include "Workshop.hpp"
#include "Workshop_test.hpp"
#include <exception>
#include <iostream>
#include <sstream>

std::ostream testOut(std::cout.rdbuf());

static void title(const char *name)
{
    std::cout << std::endl << "===== " << name << " =====" << std::endl;
}

static void note(const char *text)
{
    std::cout << "--- " << text << std::endl;
}

// Worker は Position と Statistic を値で持つ。Worker と一緒に作られ、一緒に破棄される。
static void demoComposition()
{
    title("Composition");
    note("Worker を作る");
    Worker a;
    note("関数を抜けると Worker が破棄される");
}

// Worker は Shovel を持つが、Worker が破棄されても Shovel は破棄されない。
static void demoAggregation()
{
    title("Aggregation");
    Shovel s;
    {
        Worker a;

        note("Worker a に Shovel を渡して使う");
        a.giveTool(s);
        a.use(s);
        note("Worker a を破棄する（Shovel の destructor は出ない）");
    }
    Worker b;

    note("残った Shovel を Worker b に渡して使う");
    b.giveTool(s);
    b.use(s);
    note("関数を抜ける（Worker b のあとで Shovel が破棄される）");
}

// Shovel と Hammer は Tool を継承する。Worker は複数の道具を同時に持てる。
static void demoInheritance()
{
    title("Inheritance");
    Worker a, b;
    Shovel s;
    Hammer h;

    note("Worker a に Shovel と Hammer を渡して使う");
    a.giveTool(s);
    a.giveTool(h);
    a.use(s);
    a.use(h);
    note("Shovel を Worker b に渡す（a から外れる）");
    b.giveTool(s);
    note("a は Shovel を使えない");
    try {
        a.use(s);
    } catch (const std::exception &e) {
        std::cout << "exception: " << e.what() << std::endl;
    }
    note("b は Shovel を使える。a は Hammer をまだ使える");
    b.use(s);
    a.use(h);
    note("a から Hammer を取り上げる");
    a.removeTool(h);
    note("関数を抜ける");
}

// Workshop と Worker は互いを知っているだけ。どちらが先に破棄されてもよい。
static void demoAssociation()
{
    title("Association");
    Workshop x, y;
    Worker a, b;

    note("Workshop x に a と b、Workshop y に a を登録する");
    x.registerWorker(a);
    x.registerWorker(b);
    y.registerWorker(a);
    note("x の 1 日（2 人が働く）");
    x.executeWorkDay();
    note("y の 1 日（1 人が働く）");
    y.executeWorkDay();
    note("x から a を外して、x の 1 日（1 人が働く）");
    x.releaseWorker(a);
    x.executeWorkDay();
    note("登録のない Worker は働けない");
    try {
        Worker c;

        c.work();
    } catch (const std::exception &e) {
        std::cout << "exception: " << e.what() << std::endl;
    }
    note("関数を抜ける（Worker が先に破棄され、Workshop のリストから外れる）");
}

static void unitTest()
{
    std::ostringstream sink;
    std::streambuf *stdoutBuf = std::cout.rdbuf();
    std::cout.rdbuf(sink.rdbuf());
    Worker_test::runWorkerTest();
    Workshop_test::runTestWorkshop();
    std::cout.rdbuf(stdoutBuf);
}

int main()
{
    //Demo
    try {
        demoComposition();
        demoAggregation();
        demoInheritance();
        demoAssociation();
    } catch (const std::exception &e) {
        std::cout << "unexpected exception: " << e.what() << std::endl;
    }

    //UnitTest
    title("Unit test");
    unitTest();
}
