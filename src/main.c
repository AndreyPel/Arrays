#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "arrays.h"

#include <time.h>

/**
 * Назначение: выполнить задания 1–3 работы 17.
 * Параметры: n - размер массива.
 * Возвращает 0 при успехе и -1 при ошибке.
 */
int task17(int n)
{
    double* a;
    double* b;
    double value;
    int first, last, k;

    a = calloc(n, sizeof(double));
    if (a == NULL)
    {
        puts("Ошибка выделения памяти.");
        return -1;
    }

    full_elements(a, n);
    b = calc_elements(a, n);
    if (b == NULL)
    {
        free(a);
        puts("Ошибка выделения памяти.");
        return -1;
    }

    puts("\n1. Исходный массив:");
    put_elements(a, n);
    puts("После удвоения:");
    put_elements(b, n);
    free(b);

    puts("\n2. Работа с исходным массивом");
    printf("Введите первый и последний индексы для суммы (0..%d): ", n - 1);
    if (scanf("%d%d", &first, &last) != 2 || first < 0 || last < first || last >= n)
    {
        puts("Ошибка. Неверные границы.");
        free(a);
        return -1;
    }
    printf("Сумма = %.10g\n", sum_elements(&a[first], &a[last]));

    printf("Введите число для поиска: ");
    if (scanf("%lf", &value) != 1)
    {
        puts("Ошибка ввода числа.");
        free(a);
        return -1;
    }
    k = find_element(a, n, value);
    if (k == -1)
    {
        puts("Число не найдено.");
    }
    else
    {
        printf("Индекс найденного числа = %d\n", k);
    }
    printf("Индекс минимума = %d\n", min_index(a, n));

    printf("\n3. Введите индекс удаляемого элемента (0..%d): ", n - 1);
    if (scanf("%d", &k) != 1 || k < 0 || k >= n)
    {
        puts("Ошибка. Неверный индекс.");
        free(a);
        return -1;
    }
    n = delete_k(a, n, k);
    puts("После удаления:");
    put_elements(a, n);

    k = insert_random(a, n);
    n++;
    printf("После вставки -999 по индексу %d:\n", k);
    put_elements(a, n);
    free(a);
    return 0;
}

/**
 * Назначение: выполнить ДЗ 13 на введённом массиве.
 * Параметры: a - массив, n - размер.
 * Возвращаемого значения нет.
 */
void task13(const int* a, int n)
{
    double mean;

    if (average_odd(a, n, &mean) > 0)
    {
        printf("ДЗ 13. Среднее положительных на нечётных индексах = %.10g\n", mean);
    }
    else
    {
        puts("ДЗ 13. Нет положительных элементов на нечётных индексах.");
    }
}

/**
 * Назначение: вывести результат проверки из ДЗ 14.
 * Параметры: a - массив, n - размер.
 * Возвращаемого значения нет.
 */
void task14(const int* a, int n)
{
    if (isIncreasing(a, n))
    {
        puts("ДЗ 14. Массив строго возрастает.");
    }
    else
    {
        puts("ДЗ 14. Строгого возрастания нет.");
    }
}

/**
 * Назначение: выполнить три домашних задания на одном массиве.
 * Параметры: n - количество целых чисел.
 * Возвращает 0 при успехе и -1 при ошибке.
 */
int homework(int n)
{
    int N;
    int size;
    int* array;
    int* result;

    array = calloc(n, sizeof(int));
    if (array == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        return -1;
    }

    printf("Введите %d целых чисел: ", n);
    if (read_array(array, n) == NULL)
    {
        printf("Ошибка ввода элементов массива.\n");
        free(array);
        return -1;
    }

    task13(array, n);
    task14(array, n);
    printf("ДЗ 17. Введите порядковый номер четного числа N: ");
    if (scanf("%d", &N) != 1 || N <= 0)
    {
        printf("Ошибка. N должно быть положительным.\n");
        free(array);
        return -1;
    }

    printf("\nИсходный массив:\n");
    print_array(array, n);

    result = until_even(array, n, N, &size);
    free(array);

    if (size == -1)
    {
        printf("Ошибка выделения памяти.\n");
        return -1;
    }

    if (size == 0)
    {
        printf("\nВ массиве меньше %d четных чисел.\n", N);
        return 0;
    }

    printf("\nНовый массив (элементов: %d):\n", size);
    print_array(result, size);
    free(result);

    return 0;
}

/**
 * Назначение: выбрать режим и запустить задания.
 * Параметров нет. Возвращает 0 при успехе и -1 при ошибке.
 */
int main(void)
{
    int n, mode;

    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned int)time(NULL));

    puts("1. Лабораторная работа 17");
    puts("2. Домашние задания 13, 14 и 17");
    puts("3. Все задания");
    printf("Выберите режим: ");
    if (scanf("%d", &mode) != 1 || mode < 1 || mode > 3)
    {
        puts("Ошибка выбора режима.");
        return -1;
    }
    printf("Введите размер массива: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        puts("Ошибка. Размер должен быть положительным.");
        return -1;
    }
    if (mode == 1 || mode == 3)
    {
        if (task17(n) != 0)
        {
            return -1;
        }
    }
    if (mode == 2 || mode == 3)
    {
        return homework(n);
    }
    return 0;
}
