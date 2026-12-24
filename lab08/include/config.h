#ifndef LAB08_CONFIG_H
#define LAB08_CONFIG_H

#define DB_FILENAME "database.bin"
#define MAX_RECORDS 100
#define LOW_BATTERY_LIMIT 20u

#ifdef DEBUG
#include <stdio.h>

#define LOG_DEBUG(...)                                                   \
    do {                                                                 \
        fprintf(stderr, "[DEBUG %s:%d] ", __FILE__, __LINE__);           \
        fprintf(stderr, __VA_ARGS__);                                    \
        fputc('\n', stderr);                                             \
    } while (0)

#else
#define LOG_DEBUG(...) ((void)0)
#endif

#ifdef UNITS_SI
#define SPEED_UNIT_LABEL "m/s"
#else
#define SPEED_UNIT_LABEL "km/h"
#endif

#endif