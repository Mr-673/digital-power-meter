/* ================================================================
* tests/test_phase1.c
* Unit test untuk Signal Generator
* ================================================================ */

#include "../src/signal_generator.h"
#include "stdio.h"
#include "math.h"
#include "stdlib.h"

static void assert_close(const char* name,
                      double expected,
                      double actual,
                      double tolerance) {
double err = fabs(expected - actual);
if (err <= tolerance) {
    printf("  [PASS] %-35s | expected=%.4f actual=%.4f\n",
           name, expected, actual);
} else {
    printf("  [FAIL] %-35s | expected=%.4f actual=%.4f err=%.4f\n",
           name, expected, actual, err);
}
}

int main(void) {
printf("\n");
printf("═══════════════════════════════════════════════════\n");
printf("  PHASE 1 TEST — Signal Generator Verification\n");
printf("═══════════════════════════════════════════════════\n\n");

Signal_Profile_t v_prof, i_prof;

/* ── TEST 1: Pure Resistive ── */
printf("TEST 1: Pure Resistive Load\n");
signal_init_load(&v_prof, &i_prof, LOAD_PURE_RESISTIVE, 311.127, 14.14);

double t_quarter = 0.005;
uint32_t n_quarter = (uint32_t)(t_quarter * SAMPLE_RATE_HZ);
double v_sample = signal_sample_at(&v_prof, n_quarter);
double i_sample = signal_sample_at(&i_prof, n_quarter);

assert_close("V(t) peak sign", 1.0, (v_sample > 0) ? 1.0 : -1.0, 0.1);
assert_close("I(t) peak sign (sefasa V)", 1.0, (i_sample > 0) ? 1.0 : -1.0, 0.1);

double thd_i = signal_get_thd_theoretical(&i_prof);
assert_close("THD arus teoritis (%)", 0.0, thd_i, 0.01);
printf("\n");

/* ── TEST 2: Non-Linear Rectifier ── */
printf("TEST 2: Non-Linear Rectifier\n");
signal_init_load(&v_prof, &i_prof, LOAD_NONLINEAR_RECTIFIER, 311.127, 14.14);

thd_i = signal_get_thd_theoretical(&i_prof);
printf("  [INFO] THD arus teoritis: %.2f%%\n", thd_i);
assert_close("THD arus > 80%%", 1.0, (thd_i > 80.0) ? 1.0 : 0.0, 0.1);
assert_close("Jumlah harmonik arus", 6.0, (double)i_prof.num_harmonics, 0.1);
printf("\n");

/* ── TEST 3: Inductive PF=0.7 ── */
printf("TEST 3: Inductive Load PF=0.7\n");
signal_init_load(&v_prof, &i_prof, LOAD_INDUCTIVE_PF07, 311.127, 14.14);

assert_close("Phase offset negatif (lagging)", 1.0, (i_prof.phase_offset_deg < 0) ? 1.0 : 0.0, 0.1);
assert_close("Phase angle magnitude (deg)", 45.573, fabs(i_prof.phase_offset_deg), 0.1);
printf("\n");

/* ── TEST 4: Buffer Fill ── */
printf("TEST 4: Buffer Fill\n");
double* buffer = (double*)malloc(ANALYSIS_SAMPLES * sizeof(double));
if (!buffer) {
    printf("  [FAIL] Memory allocation failed\n");
    return 1;
}

int ret = signal_fill_buffer(&v_prof, buffer, ANALYSIS_SAMPLES);
assert_close("Fill buffer return code", 0.0, (double)ret, 0.1);

double sum = 0.0;
for (int n = 0; n < ANALYSIS_SAMPLES; n++) sum += fabs(buffer[n]);
assert_close("Buffer tidak semua nol", 1.0, (sum > 1.0) ? 1.0 : 0.0, 0.1);

free(buffer);
printf("\n");

printf("═══════════════════════════════════════════════════\n");
printf("  Phase 1 Test Complete\n");
printf("  Jika semua [PASS], lanjut ke Fase 2.\n");
printf("═══════════════════════════════════════════════════\n\n");

return 0;
}
