#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {
    char panel_model[24];
    uint32_t inverter_id;
    float generation_kw;
    float efficiency;
    uint8_t protection;
} SolarController;

int main(void)
{
    SolarController db[] = {
        {"Jinko Tiger Neo 580", 101, 14.8f, 91.2f, 1},
        {"LONGi Hi-MO 6",       102, 11.3f, 83.5f, 1},
        {"Trina Vertex 550",    103,  9.7f, 88.9f, 1},
        {"Canadian CS6W",       104, 13.1f, 79.8f, 0},
        {"JA Solar DeepBlue",   105, 15.6f, 93.1f, 1},
        {"Risen Titan 600",     106,  8.4f, 84.2f, 0},
        {"Astronergy ASTRO N",  107, 12.0f, 90.0f, 1}
    };

    const size_t count = sizeof(db) / sizeof(db[0]);

    printf("sizeof(SolarController) = %lu bytes\n",
           (unsigned long)sizeof(SolarController));

    printf("offset panel_model   = %lu\n",
           (unsigned long)offsetof(SolarController, panel_model));
    printf("offset inverter_id   = %lu\n",
           (unsigned long)offsetof(SolarController, inverter_id));
    printf("offset generation_kw = %lu\n",
           (unsigned long)offsetof(SolarController, generation_kw));
    printf("offset efficiency    = %lu\n",
           (unsigned long)offsetof(SolarController, efficiency));
    printf("offset protection    = %lu\n",
           (unsigned long)offsetof(SolarController, protection));

    printf("Records in array: %lu\n", (unsigned long)count);

    FILE *file = fopen("database.bin", "wb");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    size_t written = fwrite(db, sizeof(SolarController), count, file);

    if (written != count) {
        fprintf(stderr, "fwrite error: written %lu of %lu\n",
                (unsigned long)written, (unsigned long)count);
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("fclose");
        return 1;
    }

    printf("Saved %lu records to database.bin\n", (unsigned long)written);

    return 0;
}