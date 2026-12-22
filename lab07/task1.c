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
    Drone drones[6] = {
        {101, "DJI_Mavic_3", 120.5f, 15.2f, 85},
        {102, "DJI_Air_2S", 80.0f, 18.5f, 15},
        {103, "Autel_Evo_2", 150.0f, 20.1f, 12},
        {104, "FPV_Racer", 60.0f, 35.5f, 65},
        {105, "DJI_Mini_3", 100.0f, 12.8f, 18},
        {106, "Parrot_Anafi", 90.0f, 16.4f, 55}
    };

    FILE *file = fopen("database.bin", "wb");

    if (file == NULL) {
        printf("Помилка відкриття файлу!\n");
        return 1;
    }

    printf("Розмір структури Drone: %zu байт\n", sizeof(Drone));

    size_t written = fwrite(drones, sizeof(Drone), 6, file);

    if (written != 6) {
        printf("Помилка запису даних!\n");
        fclose(file);
        return 1;
    }

    printf("Успішно записано %zu записів у database.bin\n", written);

    if (fclose(file) != 0) {
        printf("Помилка закриття файлу!\n");
        return 1;
    }

    printf("Файл успішно закрито.\n");

    return 0;
}