
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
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
    FILE *file = fopen("database.bin", "rb+");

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

    if (file_size < 0 || file_size % sizeof(SolarController) != 0) {
        fprintf(stderr, "Invalid database file size\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(SolarController);

    if (count == 0) {
        printf("Database is empty\n");
        fclose(file);
        return 1;
    }

    printf("Records in database: %zu\n", count);
    printf("Enter record index (0-%zu): ", count - 1);

    size_t index;

    if (scanf("%zu", &index) != 1 || index >= count) {
        printf("Invalid record index\n");
        fclose(file);
        return 1;
    }

    long offset = (long)(index * sizeof(SolarController));

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    SolarController record;

    if (fread(&record, sizeof(SolarController), 1, file) != 1) {
        fprintf(stderr, "Error reading record\n");
        fclose(file);
        return 1;
    }

    printf("\nCurrent record:\n");
    printf("Inverter ID: %" PRIu32 "\n", record.inverter_id);
    printf("Panel model: %s\n", record.panel_model);
    printf("Generation: %.2f kW\n", record.generation_kw);
    printf("Efficiency: %.2f%%\n", record.efficiency);
    printf("Protection: %u\n", (unsigned int)record.protection);

    printf("\nEnter new data:\n");

    printf("Inverter ID: ");
    if (scanf("%" SCNu32, &record.inverter_id) != 1) {
        printf("Invalid inverter ID\n");
        fclose(file);
        return 1;
    }

    printf("Panel model: ");
    if (scanf(" %23[^\n]", record.panel_model) != 1) {
        printf("Invalid panel model\n");
        fclose(file);
        return 1;
    }

    printf("Generation (kW): ");
    if (scanf("%f", &record.generation_kw) != 1 ||
        record.generation_kw < 0) {
        printf("Invalid generation\n");
        fclose(file);
        return 1;
    }

    printf("Efficiency (%%): ");
    if (scanf("%f", &record.efficiency) != 1 ||
        record.efficiency < 0 || record.efficiency > 100) {
        printf("Invalid efficiency\n");
        fclose(file);
        return 1;
    }

    unsigned int protection;

    printf("Protection (0 - OFF, 1 - ON): ");
    if (scanf("%u", &protection) != 1 || protection > 1) {
        printf("Invalid protection status\n");
        fclose(file);
        return 1;
    }

    record.protection = (uint8_t)protection;

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    if (fwrite(&record, sizeof(SolarController), 1, file) != 1) {
        fprintf(stderr, "Error writing record\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("fclose");
        return 1;
    }

    printf("\nRecord %zu successfully updated.\n", index);

    return 0;
}
