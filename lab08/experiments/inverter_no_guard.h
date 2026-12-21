#include <stdint.h>

typedef struct {
    char panel_model[24];
    uint32_t inverter_id;
    float generation_kw;
    float efficiency;
    uint8_t protection;
} Inverter;
