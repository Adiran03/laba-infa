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

    double *p = a;
    double *const end = a + N;
    while (p != end) {
        if (mode == 1) {
            if (scanf("%lf", p) != 1 || !isfinite(*p)) {
                fputs("Ожидалось конечное вещественное число.\n", stderr);
                return 1;
            }
        } else {
            *p = -10.0 + 20.0 * rand() / RAND_MAX;
        }
        ++p;
        printf("Заполнение, после ++p: %p%s\n", (void *)p,
               p == end ? " (за концом массива)" : "");
    }

    printf("\nАдрес массива: %p\n", (void *)&a);
    puts("Исходный массив:");
    double sum = 0.0;
    p = a;
    while (p != end) {
        printf("a[%td] = %.12g, адрес: %p\n", p - a, *p, (void *)p);
        sum += *p;
        ++p;
        printf("После ++p: %p%s\n", (void *)p,
               p == end ? " (за концом массива)" : "");
    }
    const double mean = sum / N;

    double *best = a;
    double max_deviation = -1.0;
    puts("\nОбратный проход. Отклонения от среднего:");
    while (p != a) {
        --p;
        printf("После --p: %p", (void *)p);
        const double deviation = fabs(*p - mean);
        printf(", индекс: %td, отклонение: %.12g\n", p - a, deviation);
        if (deviation >= max_deviation) {
            max_deviation = deviation;
            best = p;
        }
    }
    const ptrdiff_t position = best - a;
    const double value = *best;

    printf("\nСреднее = %.12g\n", mean);
    printf("Индекс: %td, номер: %td\n", position, position + 1);
    printf("Элемент: %.12g, отклонение: %.12g\n", value, max_deviation);
    printf("Половина: %s\n", position < N / 2 ? "первая" : "вторая");
    return 0;
}
