#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <stddef.h>
#include "inverter.h"

void analysis_filter(const Inverter *db, size_t count);
float analysis_total_generation(const Inverter *db, size_t count);
float analysis_average_generation(const Inverter *db, size_t count);
void analysis_generation_shares(const Inverter *db, size_t count);

#endif
