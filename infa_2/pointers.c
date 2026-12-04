#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif

enum { N = 8 };

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    float a[N];
    int mode;

    printf("1 — с клавиатуры, 2 — случайные числа. Ваш выбор: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        fputs("Нужно выбрать 1 или 2.\n", stderr);
        return 1;
    }
    if (mode == 1) {
        printf("Введите %d чисел. Дробная часть через точку.\n", N);
    }

    float *p = a;
    float *const end = a + N;
    while (p != end) {
        if (mode == 1) {
            if (scanf("%f", p) != 1 || !isfinite(*p)) {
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
    float sum = 0.0;
    p = a;
    while (p != end) {
        printf("a[%td] = %.12g, адрес: %p\n", p - a, *p, (void *)p);
        sum += *p;
        ++p;
        printf("После ++p: %p%s\n", (void *)p,
               p == end ? " (за концом массива)" : "");
    }
    const float mean = sum / N;

    float *best = a;
    float max_deviation = -1.0;
    puts("\nОбратный проход. Отклонения от среднего:");
    while (p != a) {
        --p;
        printf("После --p: %p", (void *)p);
        const float deviation = fabs(*p - mean);
        printf(", индекс: %td, отклонение: %.12g\n", p - a, deviation);
        if (deviation >= max_deviation) {
            max_deviation = deviation;
            best = p;
        }
    }
    const ptrdiff_t position = best - a;
    const float value = *best;

    printf("\nСреднее = %.12g\n", mean);
    printf("Индекс: %td, номер: %td\n", position, position + 1);
    printf("Элемент: %.12g, отклонение: %.12g\n", value, max_deviation);
    printf("Половина: %s\n", position < N / 2 ? "первая" : "вторая");

    int index;
    printf("\nКакой индекс заменить (0–%d)? ", N - 1);
    if (scanf("%d", &index) != 1 || index < 0 || index >= N) {
        fprintf(stderr, "Введите целый индекс от 0 до %d.\n", N - 1)
        ;
        return 1;
    }

    printf("Массив до замены:");
    for (int i = 0; i < N; ++i) {
        printf(" %.12g", *(a + i));
    }
    putchar('\n');

    *(a + index) = mean;

    printf("Массив после замены:");
    for (int i = 0; i < N; ++i) {
        printf(" %.12g", *(a + i));
    }
    putchar('\n');

    printf("a[%d] = %.12g, адрес: %p\n", index, *(a + index), (void *)(a + index));
    return 0;
}
