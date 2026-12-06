#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

/**
 * @brief Считывает вещественное число с клавиатуры.
 * @return Введённое число.
 */
double getDouble(void);

/**
 * @brief Вычисляет значение функции exp(2x).
 * @param x Аргумент функции.
 * @return Значение функции в точке x.
 */
double Y(const double x);

/**
 * @brief Вычисляет сумму ряда для exp(2x) на заданном интервале.
 * @param x Аргумент функции.
 * @param epsilon Заданная точность.
 * @return Приближённое значение суммы ряда.
 */
double seriesSum(const double x, const double epsilon);

/**
 * @brief Выводит таблицу значений функции и суммы ряда.
 * @return 0 при успешном завершении, иначе 1.
 */
int main(void)
{
    printf("Введите начало интервала (0.1):\n");
    double begin = getDouble();
    printf("Введите конец интервала (1):\n");
    double end = getDouble();
    printf("Введите шаг (0.1):\n");
    double step = getDouble();
    printf("Введите точность (0.00000625):\n");
    double e = getDouble();

    if (begin > end || step <= 0.0 || e <= 0.0)
    {
        printf("Ошибка: проверьте границы, шаг и точность.\n");
        return 1;
    }

    printf("x\tY(x)\t\tS(x)\n");
    for (double x = begin; x <= end + DBL_EPSILON; x += step)
    {
        printf("%.8g\t%.8f\t%.8f\n", x, Y(x), seriesSum(x, e));
        if (x >= end || x + step <= x)
        {
            break;
        }
    }
    return 0;
}

double Y(const double x)
{
    return exp(2.0 * x);
}

double seriesSum(const double x, const double epsilon)
{
    double term = 1.0;
    double sum = term;
    int n = 1;

    do
    {
        term = term * (2.0 * x) / n;
        if (!isfinite(term))
        {
            printf("Ошибка: член ряда слишком велик.\n");
            exit(1);
        }
        sum += term;
        n++;
    } while (fabs(term) > epsilon);

    return sum;
}

double getDouble(void)
{
    double value = 0.0;
    if (scanf("%lf", &value) != 1 || !isfinite(value))
    {
        printf("Ошибка: введите число.\n");
        exit(1);
    }
    return value;
}





