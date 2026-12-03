#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    char panel_model[24];
    uint32_t inverter_id;
    float generation_kw;
    float efficiency;
    uint8_t protection;
} SolarController;

int main(void)
{
    FILE *file = fopen("database.bin", "rb");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    long file_size = ftell(file);

    if (file_size < 0) {
        perror("ftell");
        fclose(file);
        return 1;
    }

    if (file_size % sizeof(SolarController) != 0) {
        fprintf(stderr, "Invalid database file size\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(SolarController);

    printf("File size: %ld bytes\n", file_size);
    printf("Record size: %zu bytes\n", sizeof(SolarController));
    printf("Records found: %zu\n\n", count);

    if (count == 0) {
        printf("Database is empty\n");
        fclose(file);
        return 0;
    }

    SolarController *db = malloc(count * sizeof(SolarController));

    if (db == NULL) {
        perror("malloc");
        fclose(file);
        return 1;
    }

    rewind(file);

    size_t read_count = fread(db, sizeof(SolarController), count, file);

    if (read_count != count) {
        fprintf(stderr, "fread error: read %zu of %zu records\n",
                read_count, count);
        free(db);
        db = NULL;
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("Inverters with efficiency below 85%%:\n\n");

    printf("%-12s %-24s %-15s %-12s %-12s\n",
           "Inverter ID", "Panel model", "Generation", "Efficiency", "Protection");

    printf("--------------------------------------------------------------------------\n");

    for (size_t i = 0; i < count; i++) {
        if (db[i].efficiency < 85.0f) {
            printf("%-12u %-24s %-15.1f %-12.1f %-12s\n",
                   db[i].inverter_id,
                   db[i].panel_model,
                   db[i].generation_kw,
                   db[i].efficiency,
                   db[i].protection ? "ON" : "OFF");
        }
    }

    float total_generation = 0.0f;

    for (size_t i = 0; i < count; i++) {
        total_generation += db[i].generation_kw;
    }

    float average_generation = total_generation / count;

    printf("\nTotal generation: %.2f kW\n", total_generation);
    printf("Average generation: %.2f kW\n", average_generation);

    free(db);
    db = NULL;

    return 0;
}