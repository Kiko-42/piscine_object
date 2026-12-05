#include "Worker_test.hpp"
#include "Workshop_test.hpp"

int main()
{
    Worker_test::runWorkerTest(); //TODO: このテストではテスト対象関数の標準出力は出力したくない。 module00のex01で使ったようなstd::cout.rdbuf(sink.rdbuf())を使ってうまくできないだろうか。rdbufとかsinkの考え方がいまいち理解できていないことに気づいた...
    Workshop_test::runTestWorkshop();
}
