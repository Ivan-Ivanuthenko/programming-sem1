#include <stdio.h>
#include <inttypes.h>
#include "inverter.h"

void inverter_print(const Inverter *inverter)
{
    printf("%-12" PRIu32 " %-24s %-15.1f %-12.1f %-12s\n",
           inverter->inverter_id,
           inverter->panel_model,
           inverter->generation_kw,
           inverter->efficiency,
           inverter->protection ? "ON" : "OFF");
}

int inverter_input(Inverter *inverter)
{
    uint32_t id;
    unsigned int protection;

    printf("Inverter ID: ");
    if (scanf("%" SCNu32, &id) != 1)
        return 0;

    inverter->inverter_id = id;

    printf("Panel model: ");
    if (scanf(" %23[^\n]", inverter->panel_model) != 1)
        return 0;

    printf("Generation (kW): ");
    if (scanf("%f", &inverter->generation_kw) != 1 ||
        inverter->generation_kw < 0.0f)
        return 0;

    printf("Efficiency (%%): ");
    if (scanf("%f", &inverter->efficiency) != 1 ||
        inverter->efficiency < 0.0f ||
        inverter->efficiency > 100.0f)
        return 0;

    printf("Protection (0 - OFF, 1 - ON): ");
    if (scanf("%u", &protection) != 1 || protection > 1)
        return 0;

    inverter->protection = (uint8_t)protection;

    return 1;
}

/* Incremental build test */
