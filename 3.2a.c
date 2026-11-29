#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** @brief Считывает положительное целое число. */
int getInt(void);

/**
 * @brief Считает сумму первых n членов ряда.
 * @param n Количество членов ряда.
 * @return Сумма первых n членов.
 */
double sum_calculate(const int n);

/** @brief Точка входа в программу. */
int main(void)
{
    printf("Введите n — количество членов ряда:\n");
    int n = getInt();
    printf("Сумма = %.15f\n", sum_calculate(n));
    return 0;
}

double sum_calculate(const int n)
{
    double sum = 0.0;
    double element = 1.0;

    for (int i = 0; i < n && element != 0.0; i++)
    {
        double k = i + 1.0;
        sum += element;
        element = -element / ((2.0 * k) * (2.0 * k + 1.0));
    }
    return sum;
}

int getInt(void)
{
    char input[128];
    if (fgets(input, sizeof input, stdin) == NULL ||
        (strchr(input, '\n') == NULL && !feof(stdin)))
    {
        printf("Ошибка: введите положительное целое число.\n");
        exit(EXIT_FAILURE);
    }

    char *end = NULL;
    errno = 0;
    long n = strtol(input, &end, 10);
    if (errno == ERANGE || n <= 0 || n > INT_MAX ||
        end[strspn(end, " \t\r\n")] != '\0')
    {
        printf("Ошибка: введите положительное целое число.\n");
        exit(EXIT_FAILURE);
    }
    return (int)n;
}
