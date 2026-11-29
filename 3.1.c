#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <float.h>
#include <limits.h>

/**
 * @brief Вычисляет значение функции в точке x.
 * @param x Положительное значение аргумента.
 * @return Значение функции.
 */
double Y(const double x);

/**
 * @brief Считывает с клавиатуры вещественное число.
 * @return Считанное число.
 */
double getDouble(void);

/**
 * @brief Выводит таблицу значений функции на заданном интервале.
 * @return 0 при успешном выполнении, 1 при ошибке.
 */
int main(void)
{
    printf("Введите начало интервала (1):\n");
    double beginning = getDouble();
    printf("Введите конец интервала (2):\n");
    double end = getDouble();
    printf("Введите шаг интервала (0.1):\n");
    double step = getDouble();

    if (beginning > end || step <= 0.0)
    {
        printf("Ошибка: начало должно быть не больше конца, а шаг — больше нуля.\n");
        return 1;
    }

    double steps = (end - beginning) / step;
    if (steps > INT_MAX - 1.0)
    {
        printf("Ошибка: слишком много точек.\n");
        return 1;
    }

    // Поправка учитывает погрешность деления, если конец попадает на сетку.
    int lastIndex = (int)(steps + DBL_EPSILON * steps);

    printf("x\t\tY\n");
    for (int i = 0; i <= lastIndex; i++)
    {
        double x = beginning + i * step;
        if (x > end)
        {
            x = end;
        }
        else if (beginning < 0.0 && i > 0 &&
                 fabs(x) <= 2.0 * DBL_EPSILON * fabs(beginning))
        {
            x = 0.0;
        }

        if (x <= 0.0)
        {
            printf("%.6g\t\tОтсутствует решение\n", x);
        }
        else
        {
            printf("%.6g\t\t%.6f\n", x, Y(x));
        }
    }

    return 0;
}

double Y(const double x)
{
    return 0.1 * x * x - x * log(x);
}

double getDouble(void)
{
    double value = 0.0;

    if (scanf("%lf", &value) != 1 || !isfinite(value))
    {
        printf("Ошибка: введите число. Дробную часть отделяйте точкой.\n");
        exit(1);
    }

    return value;
}
