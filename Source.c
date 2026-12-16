#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#define N 100

// Прототипы функций (Задание 1 и 2)
double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);

// Прототипы функций Задания 3 и Индивидуального (Вариант 18)
int find_min_multiple_k(double* ptr_array, int n, int k);
int find_mid_first_last(double* ptr_array, int n, int type);

// Вспомогательная функция из лабы 8
double lab8_func(double x) {
    if (fabs(x + 1.0) < 0.00001) return 0.0;
    double t = (x - 1.0) / (x + 1.0);
    return t + pow(t, 3) / 3.0 + pow(t, 5) / 5.0 + pow(t, 7) / 7.0;
}

int main() {
    setlocale(LC_ALL, ".UTF8");

    double array[N];
    int size;

    printf("Введите размер массива > ");
    scanf("%d", &size);

    if (size <= 0 || size > N) {
        printf("Ошибка: размер должен быть от 1 до %d\n", N);
        return 1;
    }

    // Заполнение и вывод исходного массива
    full_elements(array, size);
    printf("\n--- Исходный массив ---\n");
    put_elements(array, size);

    // Обработка (смена знака)
    calc_elements(array, size);
    printf("\n--- Массив после обработки (смена знака) ---\n");
    put_elements(array, size);

    // =====================================================
    // ЗАДАНИЕ 2
    // =====================================================
    printf("\n--- ЗАДАНИЕ 2 ---\n");

    int begin, end;
    printf("Введите начальный и конечный индексы (begin end): ");
    scanf("%d %d", &begin, &end);

    if (begin < 0 || end >= size || begin > end) {
        printf("Некорректные индексы!\n");
    }
    else {
        double sum = sum_elements(array, begin, end);
        printf("Сумма элементов с %d по %d = %.6lf\n", begin, end, sum);
    }

    double element;
    printf("\nВведите элемент для поиска: ");
    scanf("%lf", &element);

    int idx = find_element(array, size, element);
    if (idx == -1) {
        printf("Элемент %.4lf не найден в массиве.\n", element);
    }
    else {
        printf("Элемент %.4lf найден на позиции с индексом %d\n", element, idx);
    }

    // =====================================================
    // ЗАДАНИЕ 3 (Вариант 6)
    // =====================================================
    printf("\n--- ЗАДАНИЕ 3 (Вариант 6) ---\n");

    int k;
    printf("Введите число k (кратность): ");
    scanf("%d", &k);

    if (k == 0) {
        printf("Ошибка: k не может быть равно 0!\n");
    }
    else {
        int pos = find_min_multiple_k(array, size, k);
        if (pos == -1) {
            printf("Элементов, кратных %d, не найдено.\n", k);
        }
        else {
            printf("Порядковый номер минимального элемента, кратного %d: %d (индекс %d, значение %.4lf)\n",
                k, pos + 1, pos, array[pos]);
        }
    }

    // =====================================================
    // ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ (Вариант 18)
    // =====================================================
    printf("\n--- ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ 18 ---\n");

    int type;
    printf("Выберите тип элементов:\n");
    printf("1 - положительные\n");
    printf("2 - отрицательные\n");
    printf("3 - нулевые\n");
    printf("Ваш выбор: ");
    scanf("%d", &type);

    int mid_idx = find_mid_first_last(array, size, type);
    if (mid_idx == -1) {
        printf("Элементов выбранного типа в массиве нет (или найден только один).\n");
    }
    else {
        printf("Индекс середины между первым и последним элементом: %d (значение %.4lf)\n",
            mid_idx, array[mid_idx]);
    }

    return 0;
}

// =====================================================
// РЕАЛИЗАЦИЯ ФУНКЦИЙ
// =====================================================

double* full_elements(double* ptr_array, int n) {
    double a = 0.0, b = 5.0;
    double step = (b - a) / (n > 1 ? n - 1 : 1);
    for (int i = 0; i < n; i++) {
        double x = a + i * step;
        ptr_array[i] = lab8_func(x) * 10.0;
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        printf("array[%d] = %10.4lf\n", i, ptr_array[i]);
    }
    return n;
}

double* calc_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        *(ptr_array + i) = -*(ptr_array + i);
    }
    return ptr_array;
}

double sum_elements(double* ptr_array, int begin, int end) {
    double sum = 0.0;
    for (int i = begin; i <= end; i++) {
        sum += ptr_array[i];
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 0.0001) {
            return i;
        }
    }
    return -1;
}

int find_min_multiple_k(double* ptr_array, int n, int k) {
    int min_index = -1;
    double min_value = 0.0;

    for (int i = 0; i < n; i++) {
        int int_val = (int)round(fabs(ptr_array[i]));
        if (int_val % k == 0) {
            if (min_index == -1 || ptr_array[i] < min_value) {
                min_value = ptr_array[i];
                min_index = i;
            }
        }
    }
    return min_index;
}

// Вариант 18: индекс элемента в середине интервала между первым и последним
// type: 1 - положительные, 2 - отрицательные, 3 - нулевые
int find_mid_first_last(double* ptr_array, int n, int type) {
    int first = -1;
    int last = -1;
    int i;

    for (i = 0; i < n; i++) {
        int match = 0;

        if (type == 1 && ptr_array[i] > 0.0001) match = 1;
        else if (type == 2 && ptr_array[i] < -0.0001) match = 1;
        else if (type == 3 && fabs(ptr_array[i]) <= 0.0001) match = 1;

        if (match == 1) {
            if (first == -1) {
                first = i; // запомнили первый подходящий
            }
            last = i;      // постоянно обновляем последний
        }
    }

    if (first == -1 || last == -1) {
        return -1; // таких элементов нет
    }

    // Середина интервала индексов
    return (first + last) / 2;
}