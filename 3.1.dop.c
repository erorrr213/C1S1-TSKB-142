#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 10000
#define MAX_DIGITS 40000

/** @brief Записывает цифры факториала и возвращает их количество. */
int factorial_calculate(int n, int digits[]);

/** @brief Считывает число от 0 до MAX_N или возвращает -1 при ошибке. */
int getInt(void);

int main(void)
{
    printf("Введите n от 0 до %d:\n", MAX_N);
    int n = getInt();
    if (n < 0) {
        printf("Ошибка: введите одно целое число от 0 до %d.\n", MAX_N);
        return 1;
    }

    int digits[MAX_DIGITS];
    int size = factorial_calculate(n, digits);
    printf("%d! = ", n);
    for (int i = size - 1; i >= 0; i--) {
        printf("%d", digits[i]);
    }
    putchar('\n');
    return 0;
}

int factorial_calculate(int n, int digits[])
{
    int size = 1;
    digits[0] = 1;

    for (int multiplier = 2; multiplier <= n; multiplier++) {
        long carry = 0;
        for (int i = 0; i < size; i++) {
            long product = (long)digits[i] * multiplier + carry;
            digits[i] = (int)(product % 10);
            carry = product / 10;
        }
        while (carry > 0) {
            digits[size] = (int)(carry % 10);
            size++;
            carry /= 10;
        }
    }
    return size;
}

int getInt(void)
{
    char input[128];
    if (fgets(input, sizeof input, stdin) == NULL ||
        (strchr(input, '\n') == NULL && !feof(stdin))) {
        return -1;
    }

    char *end = NULL;
    long n = strtol(input, &end, 10);
    if (end == input || n < 0 || n > MAX_N) {
        return -1;
    }

    // После числа допускаются только пробельные символы.
    end += strspn(end, " \t\r\n\v\f");
    return *end == '\0' ? (int)n : -1;
}
