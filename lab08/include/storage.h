#ifndef LAB08_STORAGE_H
#define LAB08_STORAGE_H

#include "drone.h"
#include <stddef.h>

/* Лічильник файлових операцій. */
extern unsigned g_io_ops;

/* Збереження масиву у бінарний файл. */
int storage_save(const char *filename,
                 const Drone *drones,
                 size_t count);

/*
 * Завантаження бази даних.
 * Пам'ять звільняє функція, яка викликала storage_load(),
 * використовуючи free().
 */
Drone *storage_load(const char *filename, size_t *out_count);

/* Модифікація одного запису у файлі. */
int storage_update(const char *filename,
                   size_t index,
                   const Drone *drone);

#endif