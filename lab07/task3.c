
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t number;
    char model[24];
    float altitude;
    float speed;
    uint8_t battery;
} Drone;

int main(void)
{
    FILE *file = fopen("database.bin", "rb+");

    if (file == NULL) {
        printf("Помилка відкриття файлу!\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);

    if (fileSize < 0 || fileSize % sizeof(Drone) != 0) {
        printf("Некоректний розмір файлу!\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)fileSize / sizeof(Drone);

    int index;

    printf("Кількість записів: %zu\n", count);
    printf("Введіть індекс запису для зміни (0-%zu): ", count - 1);

    if (scanf("%d", &index) != 1 || index < 0 || (size_t)index >= count) {
        printf("Некоректний індекс!\n");
        fclose(file);
        return 1;
    }

    long offset = (long)index * sizeof(Drone);

    if (fseek(file, offset, SEEK_SET) != 0) {
        printf("Помилка позиціонування!\n");
        fclose(file);
        return 1;
    }

    Drone drone;

    if (fread(&drone, sizeof(Drone), 1, file) != 1) {
        printf("Помилка читання запису!\n");
        fclose(file);
        return 1;
    }

    printf("\nСтарі дані:\n");
    printf("ID: %u\n", drone.number);
    printf("Модель: %s\n", drone.model);
    printf("Висота: %.1f\n", drone.altitude);
    printf("Швидкість: %.1f\n", drone.speed);
    printf("Заряд: %u%%\n", drone.battery);

    printf("\nВведіть нову висоту: ");
    if (scanf("%f", &drone.altitude) != 1) {
        fclose(file);
        return 1;
    }

    printf("Введіть нову швидкість: ");
    if (scanf("%f", &drone.speed) != 1) {
        fclose(file);
        return 1;
    }

    printf("Введіть новий заряд батареї (0-100): ");
    unsigned int battery;

    if (scanf("%u", &battery) != 1 || battery > 100) {
        printf("Некоректний заряд!\n");
        fclose(file);
        return 1;
    }

    drone.battery = (uint8_t)battery;

    if (fseek(file, offset, SEEK_SET) != 0) {
        fclose(file);
        return 1;
    }

    if (fwrite(&drone, sizeof(Drone), 1, file) != 1) {
        printf("Помилка запису!\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("\nЗапис успішно змінено!\n");

    return 0;
}
