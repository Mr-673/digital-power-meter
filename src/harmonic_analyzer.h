#ifndef HARMONIC_ANALYZER_H
#define HARMONIC_ANALYZER_H

#include "common.h"
#include <stdbool.h>

typedef struct {
    double magnitude[MAX_HARMONICS + 1];
    double relative_pct[MAX_HARMONICS + 1];
    double frequency[MAX_HARMONICS + 1];
    double thd_pct;
    bool   ieee519_pass;
    uint8_t max_order_analyzed;
} Harmonic_Result_t;

double dft_harmonic_mag  (const double* buf, uint32_t len, uint8_t order);
double calc_thd_pct      (const double* buf, uint32_t len, uint8_t max_order);
void   analyze_harmonics (const double* buf, uint32_t len, uint8_t max_order, Harmonic_Result_t* result);
void   print_spectrum    (const Harmonic_Result_t* res, const char* label);
int    export_spectrum_csv(const Harmonic_Result_t* res, const char* filepath);

#endif
