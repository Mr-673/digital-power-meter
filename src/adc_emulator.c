#include "adc_emulator.h"
#include <stdlib.h>
#include <time.h>
void adc_init(ADC_Config_t* cfg, ADC_Type_t type, double v_ref) {
    if (!cfg) return;
    cfg->type = type;
    cfg->v_ref = v_ref;
    srand((unsigned int)time(NULL));
}
int adc_quantize_buffer(const ADC_Config_t* cfg, const double* in, double* out, uint32_t len) {
    if (!cfg || !in || !out) return -1;
    for(uint32_t i = 0; i < len; i++) {
        out[i] = in[i];
    }
    return 0;
}
