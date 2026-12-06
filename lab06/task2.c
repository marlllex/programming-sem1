#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t capacity = 3; // Початковий розмір: 3 цілих числа
    size_t count = 0;

    int *buffer = (int *)malloc(capacity * sizeof(int));
    if (buffer == NULL) {
        fprintf(stderr, "Помилка виділення початкової пам'яті!\n");
        return 1;
    }

    printf("Вводьте цілі числа (для зупинки введіть парне число, кратне 10, наприклад 10, 20, -30, 0):\n");

    while (1) {
        int value;
        printf("> ");
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Некоректний ввід. Завершення.\n");
            break;
        }

        // Ознака зупинки: парне число, що ділиться на 10
        if (value % 2 == 0 && value % 10 == 0) {
            printf("Виявлено термінальне число (%d). Зупинка вводу.\n", value);
            break;
        }

        // Перевірка на переповнення буфера
        if (count == capacity) {
            size_t new_capacity = capacity * 2; // Подвоєння розміру

            // Захисний патерн: приймаємо результат у тимчасовий покажчик
            int *temp = (int *)realloc(buffer, new_capacity * sizeof(int));
            if (temp == NULL) {
                fprintf(stderr, "Помилка дефіциту ресурсів при realloc! Звільняємо старий буфер.\n");
                free(buffer);
                buffer = NULL;
                return 1;
            }
            buffer = temp;
            capacity = new_capacity;
            printf("[INFO] Буфер розширено до %zu елементів.\n", capacity);
        }

        buffer[count++] = value;
    }

    printf("\nНакопичені дані (кількість: %zu, фінальна ємність: %zu):\n", count, capacity);
    for (size_t i = 0; i < count; i++) {
        printf("%d ", buffer[i]);
    }
    printf("\n");

    free(buffer);
    buffer = NULL;

    return 0;
}