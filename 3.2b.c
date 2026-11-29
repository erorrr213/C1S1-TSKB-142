#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** @brief Считывает положительное вещественное число. */
double getDouble(void);

/**
 * @brief Считает сумму членов ряда с модулем не меньше e.
 * @param e Нижняя граница модуля члена ряда.
 * @return Сумма подходящих членов.
 */
double sum_calculate(const double e);

/** @brief Точка входа в программу. */
int main(void)
{
    printf("Введите e — минимальный модуль члена ряда:\n");
    double e = getDouble();
    printf("Сумма = %.15f\n", sum_calculate(e));
    return 0;
}

double sum_calculate(const double e)
{
    double sum = 0.0;
    double element = 1.0;
    double k = 1.0;

    while (fabs(element) >= e)
    {
        sum += element;
        element = -element / ((2.0 * k) * (2.0 * k + 1.0));
        k++;
    }
    return sum;
}

double getDouble(void)
{
    char input[128];
    if (fgets(input, sizeof input, stdin) == NULL ||
        (strchr(input, '\n') == NULL && !feof(stdin)))
    {
        printf("Ошибка: введите положительное вещественное число.\n");
        exit(EXIT_FAILURE);
    }

    char *end = NULL;
    double e = strtod(input, &end);
    if (!isfinite(e) || e <= 0.0 || end[strspn(end, " \t\r\n")] != '\0')
    {
        printf("Ошибка: введите положительное вещественное число.\n");
        exit(EXIT_FAILURE);
    }
    return e;
}
