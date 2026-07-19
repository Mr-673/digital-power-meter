#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H
#include "common.h"
#include "power_calculator.h"
#include "harmonic_analyzer.h"
int  export_waveform_csv (const double* v_buf, const double* i_buf, uint32_t len, const char* filepath);
void export_summary_csv  (const Power_Result_t* results, const char** names, int count, const char* filepath);
void print_summary_table (const Power_Result_t* results, const char** names, int count);
#endif
