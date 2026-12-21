#include <stdio.h>
#include <stdlib.h>
#include "inverter.h"
#include "storage.h"
#include "analysis.h"

static const Inverter default_db[] = {
    {"Jinko Tiger Neo 580", 101, 14.8f, 91.2f, 1},
    {"LONGi Hi-MO 6", 102, 11.3f, 83.5f, 1},
    {"Trina Vertex 550", 103, 9.7f, 88.9f, 1},
    {"Canadian CS6W", 104, 13.1f, 79.8f, 0},
    {"JA Solar DeepBlue", 105, 15.6f, 93.1f, 1},
    {"Risen Titan 600", 106, 8.4f, 84.2f, 0},
    {"Astronergy ASTRO N", 107, 12.0f, 90.0f, 1}
};

static void print_all(const Inverter *db, size_t count)
{
    size_t i;

    printf("\nAll inverters:\n");
    printf("%-12s %-24s %-15s %-12s %-12s\n",
           "ID", "Panel model", "Generation", "Efficiency", "Protection");

    for (i = 0; i < count; i++)
        inverter_print(&db[i]);
}

int main(void)
{
    Inverter *db = NULL;
    size_t count = 0;
    int choice;
    size_t index;
    Inverter updated;

    if (!storage_load(&db, &count))
    {
        count = sizeof(default_db) / sizeof(default_db[0]);

        if (!storage_save(default_db, count))
        {
            printf("Error: cannot create database.\n");
            return 1;
        }

        if (!storage_load(&db, &count))
        {
            printf("Error: cannot load database.\n");
            return 1;
        }
    }

    printf("Database loaded. Records: %zu\n", count);

    do
    {
        printf("\n========== SOLAR STATION ==========\n");
        printf("1. Show all inverters\n");
        printf("2. Filter by efficiency\n");
        printf("3. Show generation statistics\n");
        printf("4. Show generation shares\n");
        printf("5. Edit inverter\n");
        printf("6. Save and exit\n");
        printf("Choose option: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            storage_free(&db);
            return 1;
        }

        switch (choice)
        {
            case 1:
                print_all(db, count);
                break;

            case 2:
                analysis_filter(db, count);
                break;

            case 3:
                printf("\nTotal generation: %.2f kW\n",
                       (double)analysis_total_generation(db, count));
                printf("Average generation: %.2f kW\n",
                       (double)analysis_average_generation(db, count));
                break;

            case 4:
                analysis_generation_shares(db, count);
                break;

            case 5:
                printf("Enter record index (0-%zu): ",
                       count == 0 ? 0 : count - 1);

                if (scanf("%zu", &index) != 1 || index >= count)
                {
                    printf("Invalid index.\n");
                    break;
                }

                updated = db[index];

                if (!inverter_input(&updated))
                {
                    printf("Invalid data. Record was not changed.\n");
                    break;
                }

                if (!storage_update(index, &updated))
                {
                    printf("Error: cannot update database.\n");
                    break;
                }

                db[index] = updated;
                printf("Record updated successfully.\n");
                break;

            case 6:
                if (storage_save(db, count))
                    printf("Database saved. Goodbye!\n");
                else
                    printf("Error: cannot save database.\n");
                break;

            default:
                printf("Unknown menu option.\n");
        }

    } while (choice != 6);

    storage_free(&db);
    return 0;
}
