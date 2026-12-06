#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 256

int main(void) {
    int n;
    printf("Введіть кількість слів N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Помилка: некоректна кількість слів.\n");
        return 1;
    }

    // Виділення масиву покажчиків на N рядків
    char **words = (char **)malloc((size_t)n * sizeof(char *));
    if (words == NULL) {
        fprintf(stderr, "Помилка виділення пам'яті під масив покажчиків!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        words[i] = NULL;
    }

    char temp_buf[MAX_WORD_LEN];
    for (int i = 0; i < n; i++) {
        printf("Введіть слово #%d: ", i + 1);
        scanf("%255s", temp_buf);

        // Виділяємо пам'ять рівно під довжину слова + '\0'
        words[i] = (char *)malloc((strlen(temp_buf) + 1) * sizeof(char));
        if (words[i] == NULL) {
            fprintf(stderr, "Помилка виділення пам'яті для слова #%d!\n", i + 1);
            for (int j = 0; j < i; j++) {
                free(words[j]);
                words[j] = NULL;
            }
            free(words);
            words = NULL;
            return 1;
        }
        strcpy(words[i], temp_buf);
    }

    printf("\nЗбережені слова в динамічній пам'яті:\n");
    for (int i = 0; i < n; i++) {
        printf("[%d]: %s (адреса: %p, розмір: %zu байт)\n",
               i, words[i], (void *)words[i], strlen(words[i]) + 1);
    }

    // Почергове звільнення пам'яті кожного слова
    for (int i = 0; i < n; i++) {
        // free(words[i]); // <-- НАВМИСНО ЗАКОМЕНТОВАНО ДЛЯ ТЕСТУ ВИТОКУ (ASAN)
        words[i] = NULL;
    }

    // Звільнення масиву покажчиків
    free(words);
    words = NULL;

    printf("\nРоботу завершено.\n");
    return 0;
}