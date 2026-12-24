#include "analysis.h"

#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Приватна функція обміну двох елементів. */
static void swap_drones(Drone *a, Drone *b)
{
    Drone temp = *a;
    *a = *b;
    *b = temp;
}

/* Фільтрація за зарядом батареї менше 20%. */
void analysis_low_battery(const Drone *drones, size_t count)
{
    if (drones == NULL || count == 0) {
        printf("База даних порожня!\n");
        return;
    }

    printf("\nБПЛА із зарядом батареї менше %u%%:\n",
           LOW_BATTERY_LIMIT);

    drone_print_header();

    size_t found = 0;

    for (size_t i = 0; i < count; i++) {
        if (drones[i].battery < LOW_BATTERY_LIMIT) {
            drone_print_row(&drones[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("Таких БПЛА не знайдено.\n");
    }
}

/* Пошук максимальної швидкості. */
void analysis_max_speed(const Drone *drones, size_t count)
{
    if (drones == NULL || count == 0) {
        printf("База даних порожня!\n");
        return;
    }

    size_t max_index = 0;

    for (size_t i = 1; i < count; i++) {
        if (drones[i].speed > drones[max_index].speed) {
            max_index = i;
        }
    }

    printf("\nБПЛА з максимальною швидкістю:\n");

    drone_print_header();
    drone_print_row(&drones[max_index]);
}

/* Сортування копії масиву за спаданням висоти. */
void analysis_top_altitude(const Drone *drones, size_t count)
{
    if (drones == NULL || count == 0) {
        printf("База даних порожня!\n");
        return;
    }

    Drone *copy = malloc(count * sizeof(Drone));

    if (copy == NULL) {
        printf("Помилка виділення пам'яті!\n");
        return;
    }

    memcpy(copy, drones, count * sizeof(Drone));

    for (size_t i = 0; i < count - 1; i++) {
        for (size_t j = 0; j < count - i - 1; j++) {
            if (copy[j].altitude < copy[j + 1].altitude) {
                swap_drones(&copy[j], &copy[j + 1]);
            }
        }
    }

    size_t top_count = count < 3 ? count : 3;

    printf("\nТри БПЛА з найбільшою висотою польоту:\n");

    drone_print_header();

    for (size_t i = 0; i < top_count; i++) {
        drone_print_row(&copy[i]);
    }

    free(copy);
}