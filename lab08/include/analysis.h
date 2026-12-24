#ifndef LAB08_ANALYSIS_H
#define LAB08_ANALYSIS_H

#include "drone.h"

/* Фільтрація БПЛА за рівнем заряду батареї. */
void analysis_low_battery(const Drone *drones, size_t count);

/* Пошук БПЛА з максимальною швидкістю. */
void analysis_max_speed(const Drone *drones, size_t count);

/* Сортування за висотою та виведення трьох найвищих БПЛА. */
void analysis_top_altitude(const Drone *drones, size_t count);

#endif