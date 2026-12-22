#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "arrays.h"

int* read_array(int* ptr_array, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (scanf("%d", &ptr_array[i]) != 1)
        {
            return NULL;
        }
    }

    return ptr_array;
}

int print_array(const int* ptr_array, int n)
{
    int i;

    printf("  Индекс | Элемент\n");
    printf("---------+------------\n");
    for (i = 0; i < n; i++)
    {
        printf("%8d | %d\n", i, ptr_array[i]);
    }

    return i;
}

int* until_even(const int* ptr_array, int n, int N, int* size)
{
    int i;
    int count = 0;
    int* result = NULL;
    int* temp;

    *size = 0;
    if (ptr_array == NULL || n <= 0 || N <= 0 || N > n)
    {
        return NULL;
    }

    for (i = 0; i < n; i++)
    {
        temp = realloc(result, (i + 1) * sizeof(int));
        if (temp == NULL)
        {
            free(result);
            *size = -1;
            return NULL;
        }

        result = temp;
        result[i] = ptr_array[i];

        if (ptr_array[i] % 2 == 0)
        {
            count++;
            if (count == N)
            {
                *size = i + 1;
                return result;
            }
        }
    }

    /* Массив закончился раньше, чем встретилось N-е четное число. */
    free(result);
    return NULL;
}

double func(double x)
{
    return x * x + 3 * x - 1;
}

double* full_elements(double* a, int n)
{
    int i;
    double h = 0;

    if (n > 1)
    {
        h = 2.0 / (n - 1);
    }
    for (i = 0; i < n; i++)
    {
        a[i] = func(i * h);
    }
    return a;
}

double* calc_elements(const double* a, int n)
{
    int i;
    double* b;

    b = calloc(n, sizeof(double));
    if (b == NULL)
    {
        return NULL;
    }
    for (i = 0; i < n; i++)
    {
        b[i] = 2 * a[i];
    }
    return b;
}

int put_elements(const double* a, int n)
{
    int i;

    if (n == 0)
    {
        puts("Массив пуст.");
        return 0;
    }
    puts("  Индекс | Элемент");
    for (i = 0; i < n; i++)
    {
        printf("%8d | %.10g\n", i, a[i]);
    }
    return n;
}

double sum_elements(double* begin, double* end)
{
    double sum = 0;

    while (begin <= end)
    {
        sum += *begin;
        begin++;
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (ptr_array[i] == element)
        {
            return i;
        }
    }
    return -1;
}

int min_index(const double* a, int n)
{
    int i;
    int k = 0;

    if (n <= 0)
    {
        return -1;
    }
    for (i = 1; i < n; i++)
    {
        if (a[i] < a[k])
        {
            k = i;
        }
    }
    return k;
}

int delete_k(double* a, int n, int k)
{
    int i;

    if (k < 0 || k >= n)
    {
        return n;
    }
    for (i = k; i < n - 1; i++)
    {
        a[i] = a[i + 1];
    }
    return n - 1;
}

int insert_random(double* a, int n)
{
    int i;
    int k = rand() % (n + 1);

    for (i = n; i > k; i--)
    {
        a[i] = a[i - 1];
    }
    a[k] = -999;
    return k;
}

int average_odd(const int* a, int n, double* mean)
{
    int i;
    int count = 0;
    double sum = 0;

    for (i = 1; i < n; i += 2)
    {
        if (a[i] > 0)
        {
            sum += a[i];
            count++;
        }
    }
    if (count > 0)
    {
        *mean = sum / count;
    }
    return count;
}

int isIncreasing(const int* a, int n)
{
    int i;

    for (i = 1; i < n; i++)
    {
        if (a[i] <= a[i - 1])
        {
            return 0;
        }
    }
    return n > 0;
}
