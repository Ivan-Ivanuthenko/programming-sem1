#include <stdio.h>
#include "analysis.h"
#include "config.h"

void analysis_filter(const Inverter *db, size_t count)
{
    size_t i;
    int found = 0;

    printf("\nInverters with efficiency below %.1f%%:\n",
           (double)MIN_EFFICIENCY);

    printf("%-12s %-24s %-15s %-12s %-12s\n",
           "ID", "Panel model", "Generation", "Efficiency", "Protection");

    for (i = 0; i < count; i++)
    {
        if (db[i].efficiency < MIN_EFFICIENCY)
        {
            inverter_print(&db[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No inverters found.\n");
}

float analysis_total_generation(const Inverter *db, size_t count)
{
    size_t i;
    float total = 0.0f;

    for (i = 0; i < count; i++)
        total += db[i].generation_kw;

    return total;
}

float analysis_average_generation(const Inverter *db, size_t count)
{
    if (count == 0)
        return 0.0f;

    return analysis_total_generation(db, count) / (float)count;
}

void analysis_generation_shares(const Inverter *db, size_t count)
{
    size_t i;
    float total = analysis_total_generation(db, count);

    printf("\nGeneration shares:\n");
    printf("%-12s %-24s %-15s %-12s\n",
           "ID", "Panel model", "Generation", "Share");

    for (i = 0; i < count; i++)
    {
        printf("%-12u %-24s %-15.2f %-11.2f%%\n",
               (unsigned int)db[i].inverter_id,
               db[i].panel_model,
               db[i].generation_kw,
               (double)PERCENT(db[i].generation_kw, total));
    }
}
