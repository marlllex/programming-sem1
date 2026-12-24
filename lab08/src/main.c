#include "main.h"
#include "config.h"
#include "drone.h"
#include "storage.h"
#include "analysis.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static void print_menu(void)
{
    printf("\n========== DATABASE OF DRONES ==========\n");
    printf("1. Створити базу даних\n");
    printf("2. Переглянути всі записи\n");
    printf("3. Фільтрація за зарядом батареї\n");
    printf("4. Знайти максимальну швидкість\n");
    printf("5. Модифікувати запис\n");
    printf("6. Три найвищі БПЛА\n");
    printf("0. Вихід\n");
    printf("=========================================\n");
    printf("Ваш вибір: ");
}

static void clear_input(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static Drone *load_database(size_t *count)
{
    Drone *drones = storage_load(DB_FILENAME, count);

    if (drones == NULL) {
        printf("Не вдалося завантажити базу даних!\n");
    }

    return drones;
}

static void create_database(void)
{
    Drone drones[] = {
        {101, "DJI_Mavic_3", 120.5f, 15.2f, 85},
        {102, "DJI_Air_2S", 80.0f, 18.5f, 15},
        {103, "Autel_Evo_2", 150.0f, 20.1f, 12},
        {104, "FPV_Racer", 60.0f, 35.5f, 65},
        {105, "DJI_Mini_3", 100.0f, 12.8f, 18},
        {106, "Parrot_Anafi", 90.0f, 16.4f, 55}
    };

    size_t count = sizeof(drones) / sizeof(drones[0]);

    if (storage_save(DB_FILENAME, drones, count)) {
        printf("Базу успішно створено! Записів: %zu\n", count);
    }
}

static void show_database(void)
{
    size_t count = 0;
    Drone *drones = load_database(&count);

    if (drones == NULL) {
        return;
    }

    printf("\nУсі записи бази даних:\n");
    drone_print_header();

    for (size_t i = 0; i < count; i++) {
        drone_print_row(&drones[i]);
    }

    free(drones);
}

static void update_database_record(void)
{
    size_t count = 0;
    Drone *drones = load_database(&count);

    if (drones == NULL) {
        return;
    }

    printf("\nДоступні записи:\n");
    drone_print_header();

    for (size_t i = 0; i < count; i++) {
        printf("%zu. ", i);
        drone_print_row(&drones[i]);
    }

    size_t index;

    printf("\nВведіть індекс запису (0-%zu): ", count - 1);

    if (scanf("%zu", &index) != 1 || index >= count) {
        printf("Некоректний індекс!\n");
        clear_input();
        free(drones);
        return;
    }

    Drone updated = drones[index];

    printf("\nВведіть нову висоту (м): ");

    if (scanf("%f", &updated.altitude) != 1 ||
        !isfinite(updated.altitude) || updated.altitude < 0.0f) {
        printf("Некоректна висота!\n");
        clear_input();
        free(drones);
        return;
    }

    printf("Введіть нову швидкість (км/год): ");

    if (scanf("%f", &updated.speed) != 1 ||
        !isfinite(updated.speed) || updated.speed < 0.0f) {
        printf("Некоректна швидкість!\n");
        clear_input();
        free(drones);
        return;
    }

    unsigned int battery;

    printf("Введіть новий заряд батареї (0-100): ");

    if (scanf("%u", &battery) != 1 || battery > 100) {
        printf("Некоректний заряд!\n");
        clear_input();
        free(drones);
        return;
    }

    updated.battery = (uint8_t)battery;

    if (storage_update(DB_FILENAME, index, &updated)) {
        printf("Запис успішно змінено!\n");
    }

    free(drones);
}

int main(void)
{
    int choice;

    do {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            printf("Некоректне введення!\n");
            clear_input();
            continue;
        }

        switch (choice) {
            case 1:
                create_database();
                break;

            case 2:
                show_database();
                break;

            case 3: {
                size_t count = 0;
                Drone *drones = load_database(&count);

                if (drones != NULL) {
                    analysis_low_battery(drones, count);
                    free(drones);
                }
                break;
            }

            case 4: {
                size_t count = 0;
                Drone *drones = load_database(&count);

                if (drones != NULL) {
                    analysis_max_speed(drones, count);
                    free(drones);
                }
                break;
            }

            case 5:
                update_database_record();
                break;

            case 6: {
                size_t count = 0;
                Drone *drones = load_database(&count);

                if (drones != NULL) {
                    analysis_top_altitude(drones, count);
                    free(drones);
                }
                break;
            }

            case 0:
                printf("\nЗавершення програми.\n");
                printf("Кількість файлових операцій: %u\n",
                       g_io_ops);
                break;

            default:
                printf("Невідомий пункт меню!\n");
                break;
        }

    } while (choice != 0);

    return 0;
}