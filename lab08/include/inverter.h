#ifndef INVERTER_H
#define INVERTER_H

#include <stdint.h>

typedef struct {
    char panel_model[24];
    uint32_t inverter_id;
    float generation_kw;
    float efficiency;
    uint8_t protection;
} Inverter;

void inverter_print(const Inverter *inverter);
int inverter_input(Inverter *inverter);

#endif
