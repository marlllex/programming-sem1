#include "drone.h"

#include "config.h"

#include <inttypes.h>
#include <math.h>
#include <stdio.h>

static void clear_input_line(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_float_value(const char *prompt, float *value)
{
    printf("%s", prompt);

    if (scanf("%f", value) != 1 ||
        !isfinite(*value) || *value < 0.0f) {
        printf("Некоректне значення!\n");
        clear_input_line();
        return 0;
    }

    return 1;
}

int drone_input(Drone *drone)
{
    unsigned long long number;
    unsigned int battery;

    if (drone == NULL) {
        return 0;
    }

    printf("Введіть ID: ");

    if (scanf("%llu", &number) != 1 ||
        number > (unsigned long long)UINT32_MAX) {
        printf("Некоректний ID!\n");
        clear_input_line();
        return 0;
    }

    printf("Введіть модель (без пробілів): ");

    if (scanf("%23s", drone->model) != 1) {
        printf("Помилка введення моделі!\n");
        clear_input_line();
        return 0;
    }

    if (!read_float_value("Введіть висоту (м): ",
                          &drone->altitude)) {
        return 0;
    }

    if (!read_float_value("Введіть швидкість (км/год): ",
                          &drone->speed)) {
        return 0;
    }

    printf("Введіть заряд батареї (0-100): ");

    if (scanf("%u", &battery) != 1 || battery > 100u) {
        printf("Некоректний заряд батареї!\n");
        clear_input_line();
        return 0;
    }

    drone->number = (uint32_t)number;
    drone->battery = (uint8_t)battery;

    clear_input_line();

    return 1;
}

void drone_print_header(void)
{
    printf("%-6s %-18s %-10s %-12s %-8s\n",
           "ID", "Model", "Altitude",
           SPEED_UNIT_LABEL, "Battery");

    printf("-------------------------------------------------------------\n");
}

void drone_print_row(const Drone *drone)
{
    double display_speed;

    if (drone == NULL) {
        return;
    }

#ifdef UNITS_SI
    display_speed = (double)KMH_TO_MS(drone->speed);
#else
    display_speed = (double)drone->speed;
#endif

    printf("%-6" PRIu32 " %-18s %-10.1f %-12.2f %-8u\n",
           drone->number,
           drone->model,
           (double)drone->altitude,
           display_speed,
           (unsigned int)drone->battery);
}