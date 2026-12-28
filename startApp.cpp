#include "startApp.h"
#include <iostream>

namespace rootFinding {

void runMenu() {
    std::cout << "\nВыберите задание:\n"
              << "\t1 - метод итераций\n"
              << "\t2 - метод половинного деления\n"
              << "\t3 - метод Ньютона\n"
              << "Ваш выбор: ";
    int choice{};
    std::cin >> choice;

    switch (static_cast<Task>(choice)) {
        case Task::iteration:
            methodIteration();
            break;
        case Task::bisection:
            methodBisection();
            break;
        case Task::newton:
            methodNewton();
            break;
        default:
            std::cout << "Нет такого пункта меню\n";
            break;
    }
}

void startApp() {
    char answer{'y'};
    while (answer == 'y') {
        runMenu();
        std::cout << "\nПродолжить? (y/n): ";
        std::cin >> answer;
    }
}

}
