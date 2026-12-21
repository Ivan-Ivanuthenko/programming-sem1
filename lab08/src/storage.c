#include <stdio.h>
#include <stdlib.h>
#include "storage.h"

#define DATABASE_FILE "database.bin"

int storage_load(Inverter **db, size_t *count)
{
    FILE *file;
    long file_size;
    size_t records_read;

    if (db == NULL || count == NULL)
        return 0;

    *db = NULL;
    *count = 0;

    file = fopen(DATABASE_FILE, "rb");
    if (file == NULL)
        return 0;

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return 0;
    }

    file_size = ftell(file);
    if (file_size < 0 || file_size % (long)sizeof(Inverter) != 0)
    {
        fclose(file);
        return 0;
    }

    *count = (size_t)file_size / sizeof(Inverter);

    if (*count == 0)
    {
        fclose(file);
        return 1;
    }

    *db = malloc(*count * sizeof(Inverter));
    if (*db == NULL)
    {
        *count = 0;
        fclose(file);
        return 0;
    }

    rewind(file);
    records_read = fread(*db, sizeof(Inverter), *count, file);

    if (records_read != *count)
    {
        free(*db);
        *db = NULL;
        *count = 0;
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

int storage_save(const Inverter *db, size_t count)
{
    FILE *file;
    size_t written;

    file = fopen(DATABASE_FILE, "wb");
    if (file == NULL)
        return 0;

    written = fwrite(db, sizeof(Inverter), count, file);

    if (fclose(file) != 0 || written != count)
        return 0;

    return 1;
}

int storage_update(size_t index, const Inverter *record)
{
    FILE *file;

    if (record == NULL)
        return 0;

    file = fopen(DATABASE_FILE, "rb+");
    if (file == NULL)
        return 0;

    if (fseek(file, (long)(index * sizeof(Inverter)), SEEK_SET) != 0)
    {
        fclose(file);
        return 0;
    }

    if (fwrite(record, sizeof(Inverter), 1, file) != 1)
    {
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0)
        return 0;

    return 1;
}

void storage_free(Inverter **db)
{
    if (db != NULL && *db != NULL)
    {
        free(*db);
        *db = NULL;
    }
}
