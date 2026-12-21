#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>
#include "inverter.h"

int storage_load(Inverter **db, size_t *count);
int storage_save(const Inverter *db, size_t count);
int storage_update(size_t index, const Inverter *record);
void storage_free(Inverter **db);

#endif
