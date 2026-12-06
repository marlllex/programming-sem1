#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    printf("Введіть розмір масиву N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Помилка: некоректний розмір масиву.\n");
        return 1;
    }

    // Виділення пам'яті через malloc
    float *arr = (float *)malloc((size_t)n * sizeof(float));
    if (arr == NULL) {
        fprintf(stderr, "Критична помилка: дефіцит RAM, не вдалося виділити пам'ять!\n");
        return 1;
    }

    printf("Введіть %d дійсних чисел (float):\n", n);
    for (int i = 0; i < n; i++) {
        printf("arr[%d] = ", i);
        if (scanf("%f", &arr[i]) != 1) {
            fprintf(stderr, "Помилка вводу даних.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    float min_val = arr[0];
    float max_val = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    printf("\nМінімальне значення: %.2f\n", min_val);
    printf("Максимальне значення: %.2f\n", max_val);
    printf("Різниця (max - min): %.2f\n", max_val - min_val);

    // Очищення ресурсів та занулення покажчика
    free(arr);
    arr = NULL;

    return 0;
}