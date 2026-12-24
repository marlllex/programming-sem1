#ifndef LAB08_DRONE_H
#define LAB08_DRONE_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t number;
    char model[24];
    float altitude;
    float speed;
    uint8_t battery;
} Drone;

/* Перетворення швидкості з км/год у м/с. */
#define KMH_TO_MS(v) ((v) / 3.6f)

/* Безпечна альтернатива макросу. */
static inline float kmh_to_ms_inline(float value)
{
    return value / 3.6f;
}

int drone_input(Drone *drone);

void drone_print_header(void);

void drone_print_row(const Drone *drone);

#endif