#pragma once

namespace rootFinding {

enum class Task {
    iteration = 1,
    bisection = 2,
    newton = 3
};

void startApp();

void methodIteration();
void methodBisection();
void methodNewton();

double calcIteration(double x0, double k, double eps, int& count);
double calcBisection(double left, double right, double k, double eps, int& count);
double calcNewton(double x0, double k, double eps, int& count);

}
