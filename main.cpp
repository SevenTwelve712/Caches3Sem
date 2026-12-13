#include "tests/tests.hpp"
#include <clocale>
#include <cstdlib>
#include <ctime>

int main()
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(0));

    runShortDemo();      // короткая демонстрация FIFO и LRU
    runFullExperiment(); // расчёт таблицы на 12 сочетаний

    return 0;
}
