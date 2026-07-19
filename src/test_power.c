#include <stdio.h>
#include <math.h>
#include "power_calculator.h"

/* Definisi konstanta Pi jika belum ada di common.h */
#ifndef PM_PI
#define PM_PI 3.14159265358979323846
#endif
#ifndef PM_TWO_PI
#define PM_TWO_PI (2.0 * PM_PI)
#endif

#define SAMPLES 100

int main() {
double v_buf[SAMPLES];
double i_buf[SAMPLES];

/* Setup Parameter Gelombang */
double v_peak = 220.0 * sqrt(2.0);
double i_peak = 10.0 * sqrt(2.0);
double phase_shift = 30.0 * (PM_PI / 180.0); /* 30 Derajat */

/* Generate Gelombang Sinusoidal */
for (int n = 0; n < SAMPLES; n++) {
    double theta = PM_TWO_PI * (double)n / SAMPLES;
    v_buf[n] = v_peak * sin(theta);
    i_buf[n] = i_peak * sin(theta - phase_shift); 
}

/* Proses Kalkulasi */
Power_Result_t result;
calc_full_result(v_buf, i_buf, SAMPLES, &result);

/* Verifikasi Hasil */
printf("\n=== HASIL VALIDASI POWER CALCULATOR ===\n");
printf("%-20s | %-15s | %-15s\n", "Parameter", "Nilai Teoritis", "Hasil Kalkulasi");
printf("---------------------|-----------------|-----------------\n");
printf("%-20s | ~220.00 V       | %7.2f V\n", "V_rms", result.V_rms);
printf("%-20s | ~10.00 A        | %7.2f A\n", "I_rms", result.I_rms);
printf("%-20s | ~0.866 Lagging  | %7.3f %s\n", "Power Factor", result.power_factor, result.pf_type);
printf("%-20s | ~30.00 deg      | %7.2f deg\n", "Sudut Fasa", result.phase_angle_deg);
printf("%-20s | ~1905.26 W      | %7.2f W\n", "Daya Aktif (P)", result.P_watt);
printf("%-20s | ~1100.00 VAR    | %7.2f VAR\n", "Daya Reaktif (Q)", result.Q_var);
printf("%-20s | ~2200.00 VA     | %7.2f VA\n", "Daya Semu (S)", result.S_va);
printf("=======================================\n\n");

return 0;
}
