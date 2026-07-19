#include "harmonic_analyzer.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

double dft_harmonic_mag(const double* buf, uint32_t len, uint8_t order) {
    if (!buf || len == 0) return 0.0;
    double re = 0.0, im = 0.0;
    double N  = (double)len;
    double k  = (double)order;
    for (uint32_t n = 0; n < len; n++) {
        double angle = PM_TWO_PI * k * (double)n / N;
        re += buf[n] * cos(angle);
        im += buf[n] * sin(angle);
    }
    return sqrt((re*re + im*im)) * (2.0 / N);
}

double calc_thd_pct(const double* buf, uint32_t len, uint8_t max_order) {
    double H1 = dft_harmonic_mag(buf, len, 1);
    if (H1 < 1e-10) return 0.0;
    double sum_sq = 0.0;
    for (uint8_t h = 2; h <= max_order; h++) {
        double Hk = dft_harmonic_mag(buf, len, h);
        sum_sq += Hk * Hk;
    }
    return (sqrt(sum_sq) / H1) * 100.0;
}

void analyze_harmonics(const double* buf, uint32_t len, uint8_t max_order, Harmonic_Result_t* result) {
    if (!buf || !result) return;
    memset(result, 0, sizeof(Harmonic_Result_t));
    result->max_order_analyzed = max_order;
    double H1 = dft_harmonic_mag(buf, len, 1);
    for (uint8_t h = 1; h <= max_order && h <= MAX_HARMONICS; h++) {
        double mag = dft_harmonic_mag(buf, len, h);
        result->magnitude[h] = mag;
        result->frequency[h] = h * GRID_FREQ_HZ;
        result->relative_pct[h] = (H1 > 1e-10) ? (mag / H1) * 100.0 : 0.0;
    }
    result->thd_pct = calc_thd_pct(buf, len, max_order);
    result->ieee519_pass = (result->thd_pct <= IEEE519_THD_CURRENT_LIMIT);
}

void print_spectrum(const Harmonic_Result_t* res, const char* label) {
    if (!res) return;
    printf("\n--- SPECTRUM: %s ---\n", label);
    for (uint8_t h = 1; h <= res->max_order_analyzed; h++) {
        printf("H%d: %.2f%%\n", h, res->relative_pct[h]);
    }
    printf("THD: %.2f%%\n", res->thd_pct);
}
