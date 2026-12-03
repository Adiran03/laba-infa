#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

enum { N = 8 };

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    double a[N];
    int mode;

    printf("1 — с клавиатуры, 2 — случайные числа. Ваш выбор: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        fputs("Нужно выбрать 1 или 2.\n", stderr);
        return 1;
    }
    if (mode == 1) {
        printf("Введите %d чисел. Дробная часть через точку.\n", N);
    } else {
        srand((unsigned)time(NULL));
    }

    for (int i = 0; i < N; ++i) {
        if (mode == 1) {
            if (scanf("%lf", &a[i]) != 1 || !isfinite(a[i])) {
                fputs("Ожидалось конечное вещественное число.\n", stderr);
                return 1;
            }
        } else {
            a[i] = -10.0 + 20.0 * rand() / RAND_MAX;
        }
    }

    printf("\nАдрес массива: %p\n", (void *)&a);
    puts("Исходный массив:");
    double sum = 0.0;
    for (int i = 0; i < N; ++i) {
        printf("a[%d] = %.12g, адрес: %p\n", i, a[i], (void *)&a[i]);
        sum += a[i];
    }
    const double mean = sum / N;

    int best_index = 0;
    double max_deviation = -1.0;
    puts("\nОтклонения от среднего:");
    for (int i = 0; i < N; ++i) {
        const double deviation = fabs(a[i] - mean);
        printf("a[%d]: %.12g\n", i, deviation);
        if (deviation > max_deviation) {
            max_deviation = deviation;
            best_index = i;
        }
    }
    const ptrdiff_t position = best_index;
    const double value = a[best_index];

    printf("\nСреднее = %.12g\n", mean);
    printf("Индекс: %td, номер: %td\n", position, position + 1);
    printf("Элемент: %.12g, отклонение: %.12g\n", value, max_deviation);
    printf("Половина: %s\n", position < N / 2 ? "первая" : "вторая");
    return 0;
}
