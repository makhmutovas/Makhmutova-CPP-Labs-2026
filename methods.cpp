#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

namespace rootFinding {
namespace {

const int kMaxIterations{10000};
const int outputPrecision{12};
const double kRootValue{0.0};
const double kBisectionDivisor{2.0};

[[nodiscard]] double f(double x, double k) {
    return x - k * std::cos(x);
}

[[nodiscard]] double fDerivative(double x, double k) {
    return 1 + k * std::sin(x);
}

[[nodiscard]] double phi(double x, double k) {
    return k * std::cos(x);
}

[[nodiscard]] bool hasSignChange(double left, double right, double k) {
    return (f(left, k) < kRootValue) != (f(right, k) < kRootValue);
}

[[nodiscard]] double readDouble(const char* prompt) {
    double value{};
    std::cout << prompt;
    std::cin >> value;
    return value;
}

void printResult(double root, const int count) {
    if (count < kMaxIterations) {
        std::cout << std::setprecision(outputPrecision)
                  << "Корень: " << root
                  << "\nИтераций N = " << count << '\n';
    } else {
        std::cout << "Корень не найден (метод расходится, достигнут лимит "
                  << kMaxIterations << " итераций)\n";
    }
}

}

[[nodiscard]] double calcIteration(double x0, double k, double eps, int& count) {
    double x{x0};
    count = 0;
    while (count < kMaxIterations) {
        double next{phi(x, k)};
        ++count;
        if (std::abs(next - x) < eps) {
            return next;
        }
        x = next;
    }
    return x;
}

[[nodiscard]] double calcNewton(double x0, double k, double eps, int& count) {
    double x{x0};
    count = 0;
    while (count < kMaxIterations) {
        double next{x - f(x, k) / fDerivative(x, k)};
        ++count;
        if (std::abs(next - x) < eps) {
            return next;
        }
        x = next;
    }
    return x;
}


[[nodiscard]] double calcBisection(double left, double right, const double k, const double eps, int& count) {
    bool leftNegative{f(left, k) < kRootValue};
    count = 0;
    while (right - left >= eps && count < kMaxIterations) {  //
        double middle{(left + right) / kBisectionDivisor};
        double fMiddle{f(middle, k)};
        ++count;
        if ((fMiddle < kRootValue) == leftNegative) {
            left = middle;
        } else {
            right = middle;
        }
    }
    return (left + right) / kBisectionDivisor;
}

void methodIteration() {
    std::cout << "\n--- Метод итераций: x - k*cos(x) = 0 ---\n";
    double k{readDouble("Коэффициент k при cos(x): ")};
    double x0{readDouble("Начальное приближение x0: ")};
    double eps{readDouble("Погрешность (например (1е-6): ")};
    if (!std::cin){
        return;
    }

    int count{};
    double root{calcIteration(x0, k, eps, count)};
    printResult(root, count);
}

void methodBisection() {
    std::cout << "\n--- Метод половинного деления: x - k*cos(x) = 0 ---\n";
    double k{readDouble("Коэффициент k при cos(x): ")};
    double eps{readDouble("Погрешность (например (1е-6): ")};

    double first{readDouble("Первая граница отрезка: ")};
    double second{readDouble("Вторая граница отрезка: ")};
    if (!std::cin){
        return;
    }

    double left{std::min(first, second)};
    double right{std::max(first, second)};

    if (!hasSignChange(left, right, k)) {
        std::cout << "На концах отрезка одинаковые знаки функции, корень не гарантирован\n";
        return;
    }

    int count{};
    double root{calcBisection(left, right, k, eps, count)};
    printResult(root, count);
}

void methodNewton() {
    std::cout << "\n--- Метод Ньютона: x - k*cos(x) = 0 ---\n";
    double k{readDouble("Коэффициент k при cos(x): ")};
    double x0{readDouble("Начальное приближение x0: ")};
    double eps{readDouble("Погрешность (например (1е-6): ")};
    if (!std::cin){
        return;
    }
    
    int count{};
    double root{calcNewton(x0, k, eps, count)};
    printResult(root, count);
}

}
