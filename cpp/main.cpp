#include "ConsoleNotifier.h"
#include "Logger.h"
#include "Monitor.h"
#include "Operator.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    // Консоль в UTF-8, чтобы русский текст выводился корректно.
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    // Все объекты живут на стеке: утечек и ручного delete больше нет.
    Monitor monitor;
    ConsoleNotifier notifier;
    Logger logger("events.log"); // журнал событий и измерений

    monitor.addObserver(&notifier);
    monitor.addEventSubscriber(&logger);

    Operator op(&monitor); // датчики загружает пункт меню 4
    op.runConsoleMenu();

    return 0;
}
