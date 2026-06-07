#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Исходная функция: f(x) = cos(x) - (x-1)^2
double f(double x) { return cos(x) - pow(x - 1, 2); }

// Производная: f'(x) = -sin(x) - 2(x-1)
double df(double x) { return -sin(x) - 2 * (x - 1); }

// Для метода простых итераций используем x_{n+1} = x_n + lambda * f(x_n)
// На отрезке [1, 2] производная f'(x) примерно от -0.8 до -2.8.
// Возьмем lambda = 0.3 для стабильной сходимости.
double g(double x)
{
    double lambda = 0.3;
    return x + lambda * f(x);
}

void bisection(double a, double b, double eps)
{
    cout << "\n--- Метод половинного деления ---\n";
    cout << setw(5) << "N" << setw(15) << "an" << setw(15) << "bn" << setw(15) << "bn-an" << endl;
    int n = 0;
    while ((b - a) > eps && n < 100)
    {
        double c = (a + b) / 2;
        cout << setw(5) << n++ << setw(15) << a << setw(15) << b << setw(15) << b - a << endl;
        if (f(a) * f(c) < 0)
            b = c;
        else
            a = c;
    }
    cout << "Результат: " << (a + b) / 2 << endl;
}

void newton(double x0, double eps)
{
    cout << "\n--- Метод Ньютона ---\n";
    cout << setw(5) << "N" << setw(15) << "Xn" << setw(15) << "Xn+1" << setw(15) << "diff" << endl;
    double x1;
    int n = 0;
    while (n < 100)
    {
        double der = df(x0);
        if (abs(der) < 1e-10)
            break; // Защита от деления на 0
        x1 = x0 - f(x0) / der;
        cout << setw(5) << n++ << setw(15) << x0 << setw(15) << x1 << setw(15) << abs(x1 - x0) << endl;
        if (abs(x1 - x0) < eps)
            break;
        x0 = x1;
    }
}

void simpleIteration(double x0, double eps)
{
    cout << "\n--- Метод простых итераций ---\n";
    cout << setw(5) << "N" << setw(15) << "Xn" << setw(15) << "Xn+1" << setw(15) << "diff" << endl;
    double x1;
    int n = 0;
    while (n < 100)
    {
        x1 = g(x0);
        cout << setw(5) << n++ << setw(15) << x0 << setw(15) << x1 << setw(15) << abs(x1 - x0) << endl;
        if (abs(x1 - x0) < eps)
            break;
        x0 = x1;
    }
}

int main()
{
    // Используй начальное приближение 1.2 или 1.4 для корня на [1, 2]
    bisection(1.0, 2.0, 1e-4);
    newton(1.2, 1e-4);
    simpleIteration(1.2, 1e-4);
    return 0;
}
