
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint32_t number;
    char model[24];
    float altitude;
    float speed;
    uint8_t battery;
} Drone;

int main(void)
{
    FILE *file = fopen("database.bin", "rb");

    if (file == NULL) {
        printf("Помилка відкриття файлу!\n");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return 1;
    }

    long fileSize = ftell(file);

    if (fileSize < 0 || fileSize % sizeof(Drone) != 0) {
        printf("Некоректний розмір файлу!\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)fileSize / sizeof(Drone);

    printf("Розмір файлу: %ld байт\n", fileSize);
    printf("Кількість записів: %zu\n", count);

    Drone *drones = malloc(count * sizeof(Drone));

    if (drones == NULL) {
        printf("Помилка виділення пам'яті!\n");
        fclose(file);
        return 1;
    }

    rewind(file);

    size_t readCount = fread(drones, sizeof(Drone), count, file);

    if (readCount != count) {
        printf("Помилка читання файлу!\n");
        free(drones);
        fclose(file);
        return 1;
    }

    printf("\nБПЛА із зарядом батареї менше 20%%:\n");
    printf("----------------------------------------------------------\n");
    printf("ID\tМодель\t\tВисота\tШвидкість\tЗаряд\n");

    for (size_t i = 0; i < count; i++) {
        if (drones[i].battery < 20) {
            printf("%u\t%-16s\t%.1f\t%.1f\t\t%u%%\n",
                   drones[i].number,
                   drones[i].model,
                   drones[i].altitude,
                   drones[i].speed,
                   drones[i].battery);
        }
    }

    size_t maxIndex = 0;

    for (size_t i = 1; i < count; i++) {
        if (drones[i].speed > drones[maxIndex].speed) {
            maxIndex = i;
        }
    }

    printf("\nБПЛА з максимальною швидкістю:\n");
    printf("ID: %u\n", drones[maxIndex].number);
    printf("Модель: %s\n", drones[maxIndex].model);
    printf("Швидкість: %.1f\n", drones[maxIndex].speed);

    free(drones);
    drones = NULL;

    fclose(file);

    return 0;
}
