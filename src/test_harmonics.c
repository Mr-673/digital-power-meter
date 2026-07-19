#include <stdio.h>
#include <math.h>
#include "harmonic_analyzer.h"

#define SAMPLES 100
#define MAX_ORD 5

int main() {
    double buffer[SAMPLES];
    Harmonic_Result_t result;
    for (int n = 0; n < SAMPLES; n++) {
        double theta = PM_TWO_PI * (double)n / SAMPLES;
        buffer[n] = 1.0 * sin(theta) + 0.2 * sin(3.0 * theta);
    }
    analyze_harmonics(buffer, SAMPLES, MAX_ORD, &result);
    printf("THD: %.2f%%\n", result.thd_pct);
    return 0;
}
