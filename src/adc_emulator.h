#ifndef ADC_EMULATOR_H
#define ADC_EMULATOR_H
#include "common.h"
#include <stdint.h>
typedef enum { ADC_8BIT, ADC_16BIT } ADC_Type_t;
typedef struct { ADC_Type_t type; double v_ref; } ADC_Config_t;
void adc_init(ADC_Config_t* cfg, ADC_Type_t type, double v_ref);
int  adc_quantize_buffer(const ADC_Config_t* cfg, const double* in, double* out, uint32_t len);
#endif
