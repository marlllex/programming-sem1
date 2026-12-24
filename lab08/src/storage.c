#include "storage.h"

#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

unsigned g_io_ops = 0;

static unsigned s_error_count = 0;

/* Приватна функція відкриття файлу. */
static FILE *open_binary_file(const char *filename,
                              const char *mode)
{
    FILE *file = fopen(filename, mode);
    g_io_ops++;

    if (file == NULL) {
        s_error_count++;
    }

    return file;
}

/* Приватна функція закриття файлу. */
static int close_binary_file(FILE *file)
{
    if (file == NULL) {
        return 0;
    }

    g_io_ops++;

    return fclose(file) == 0;
}

/* Збереження всієї бази даних. */
int storage_save(const char *filename,
                 const Drone *drones,
                 size_t count)
{
    LOG_DEBUG("storage_save: count=%zu", count);

    if (filename == NULL ||
        count > MAX_RECORDS ||
        (count > 0 && drones == NULL)) {
        return 0;
    }

    FILE *file = open_binary_file(filename, "wb");

    if (file == NULL) {
        return 0;
    }

    size_t written = 0;

    if (count > 0) {
        written = fwrite(drones, sizeof(Drone), count, file);
        g_io_ops++;
    }

    int close_ok = close_binary_file(file);

    if (written != count || !close_ok) {
        printf("Помилка збереження бази!\n");
        return 0;
    }

    LOG_DEBUG("Successfully saved %zu records", written);

    return 1;
}

/* Завантаження бази даних у динамічну пам'ять. */
Drone *storage_load(const char *filename,
                    size_t *out_count)
{
    LOG_DEBUG("storage_load");

    if (filename == NULL || out_count == NULL) {
        return NULL;
    }

    *out_count = 0;

    FILE *file = open_binary_file(filename, "rb");

    if (file == NULL) {
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        g_io_ops++;
        close_binary_file(file);
        return NULL;
    }

    g_io_ops++;

    long file_size = ftell(file);
    g_io_ops++;

    if (file_size < 0 ||
        file_size % (long)sizeof(Drone) != 0) {
        printf("Некоректний розмір файлу!\n");
        close_binary_file(file);
        return NULL;
    }

    size_t count = (size_t)file_size / sizeof(Drone);

    if (count == 0 || count > MAX_RECORDS) {
        close_binary_file(file);
        return NULL;
    }

    Drone *drones = malloc(count * sizeof(Drone));

    if (drones == NULL) {
        close_binary_file(file);
        return NULL;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        g_io_ops++;
        free(drones);
        close_binary_file(file);
        return NULL;
    }

    g_io_ops++;

    size_t read_count = fread(drones, sizeof(Drone), count, file);
    g_io_ops++;

    int close_ok = close_binary_file(file);

    if (read_count != count || !close_ok) {
        printf("Помилка читання бази!\n");
        free(drones);
        return NULL;
    }

    *out_count = count;

    LOG_DEBUG("Successfully loaded %zu records", count);

    return drones;
}

/* Зміна одного запису без перезапису всієї бази. */
int storage_update(const char *filename,
                   size_t index,
                   const Drone *drone)
{
    LOG_DEBUG("storage_update: index=%zu", index);

    if (filename == NULL || drone == NULL ||
        index > (size_t)LONG_MAX / sizeof(Drone)) {
        return 0;
    }

    FILE *file = open_binary_file(filename, "rb+");

    if (file == NULL) {
        return 0;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        g_io_ops++;
        close_binary_file(file);
        return 0;
    }

    g_io_ops++;

    long file_size = ftell(file);
    g_io_ops++;

    if (file_size < 0 ||
        file_size % (long)sizeof(Drone) != 0 ||
        index >= (size_t)file_size / sizeof(Drone)) {
        close_binary_file(file);
        return 0;
    }

    long offset = (long)(index * sizeof(Drone));

    if (fseek(file, offset, SEEK_SET) != 0) {
        g_io_ops++;
        close_binary_file(file);
        return 0;
    }

    g_io_ops++;

    size_t written = fwrite(drone, sizeof(Drone), 1, file);
    g_io_ops++;

    int close_ok = close_binary_file(file);

    if (written != 1 || !close_ok) {
        printf("Помилка зміни запису!\n");
        return 0;
    }

    LOG_DEBUG("Record %zu successfully updated", index);

    return 1;
}