#include <stdio.h>

/** @brief Точка входа в программу. */
int main(void)
{
    printf("Числа, у которых суммы крайних и средних цифр равны\n");
    printf("и которые делятся на 6 и 27:\n");

    for (int x = 1000; x <= 9999; x++)
    {
        int first = x / 1000;
        int second = x / 100 % 10;
        int third = x / 10 % 10;
        int fourth = x % 10;

        if (first + fourth == second + third && x % 6 == 0 && x % 27 == 0)
        {
            printf("%d\n", x);
        }
    }
    return 0;
}
