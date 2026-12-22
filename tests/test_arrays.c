#include <stdio.h>
#include <stdlib.h>
#include "arrays.h"

/**
 * Назначение: проверить размер, содержимое и наличие отдельной копии.
 * Параметры:
 * array, n - исходный массив и его размер;
 * N - номер четного числа;
 * expected - ожидаемый размер результата.
 * Возвращает 1, если проверка пройдена, иначе 0.
 */
int check(const int* array, int n, int N, int expected)
{
    int i;
    int size = -1;
    int ok;
    int* result;

    result = until_even(array, n, N, &size);
    ok = (size == expected);
    if (expected == 0)
    {
        ok = ok && result == NULL;
    }
    else
    {
        ok = ok && result != NULL && result != array;
        for (i = 0; i < expected && ok; i++)
        {
            if (result[i] != array[i])
            {
                ok = 0;
            }
        }
    }

    if (!ok)
    {
        printf("FAIL: n = %d, N = %d, expected = %d, size = %d\n",
            n, N, expected, size);
    }
    if (result != array)
    {
        free(result);
    }
    return ok;
}

/**
 * Назначение: проверить функции работы с массивами.
 * Параметров нет.
 * Возвращает 0, если пройдены все тесты, иначе 1.
 */
int main(void)
{
    int a[] = { 7, 4, 9, -2, 5, 0, 3 };
    int b[] = { 2, 2, 6 };
    int c[] = { 1, -3, 5 };
    int passed = 0;
    int d[] = { -5, 2, 8, 5, 3, -1 };
    int e[] = { -3, 0, 9 };
    int equal[] = { 1, 2, 2 };
    double x[3];
    double y[] = { 5, -2, -2 };
    double* copy;
    double mean;
    int k;

    full_elements(x, 3);
    passed += (x[0] == -1 && x[1] == 3 && x[2] == 9);
    copy = calc_elements(x, 3);
    passed += (copy != NULL && copy != x && copy[0] == -2 && copy[1] == 6 && copy[2] == 18);
    free(copy);
    passed += (sum_elements(x, x + 2) == 11);
    passed += (sum_elements(x + 1, x + 1) == 3);
    passed += (find_element(y, 3, -2) == 1);
    passed += (find_element(y, 3, 0) == -1);
    passed += (min_index(y, 3) == 1);
    passed += (delete_k(x, 3, 1) == 2 && x[0] == -1 && x[1] == 9);
    k = insert_random(x, 2);
    passed += (k >= 0 && k <= 2 && x[k] == -999 &&
        x[k == 0 ? 1 : 0] == -1 && x[k == 2 ? 1 : 2] == 9);
    full_elements(x, 1);
    passed += (x[0] == -1 && delete_k(x, 1, 0) == 0);
    passed += (insert_random(x, 0) == 0 && x[0] == -999);
    passed += (average_odd(d, 6, &mean) == 2 && mean == 3.5);
    passed += (average_odd(e, 3, &mean) == 0);
    passed += isIncreasing(e, 3);
    passed += isIncreasing(e, 1);
    passed += !isIncreasing(equal, 3);
    passed += !isIncreasing(a, 7);

    passed += check(a, 7, 1, 2);
    passed += check(a, 7, 2, 4);
    passed += check(a, 7, 3, 6);
    passed += check(a, 7, 4, 0);
    passed += check(b, 3, 1, 1);
    passed += check(b, 3, 3, 3);
    passed += check(b, 3, 4, 0);
    passed += check(c, 3, 1, 0);
    passed += check(b, 1, 1, 1);
    passed += check(a, 7, 0, 0);
    passed += check(NULL, 0, 1, 0);

    printf("Passed: %d/28\n", passed);
    return passed != 28;
}
