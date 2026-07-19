/* ================================================================
 * common.h — Konstanta Global & Type Definitions
 * File ini di-include oleh SEMUA modul lain
 * ================================================================ */

#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ── Konstanta Matematika ── */
#define PM_PI           3.14159265358979323846
#define PM_TWO_PI       6.28318530717958647692
#define PM_SQRT2        1.41421356237309504880

/* ── Konstanta Sistem Kelistrikan ── */
#define GRID_FREQ_HZ        50.0        /* Frekuensi PLN Indonesia    */
#define NOMINAL_VOLTAGE     220.0       /* Tegangan nominal RMS [V]   */
#define NOMINAL_VPEAK       311.127     /* 220 × √2                   */
#define SAMPLE_RATE_HZ      6400        /* 128 samples per cycle      */
#define SAMPLES_PER_CYCLE   128         /* 6400 / 50                  */
#define MAX_HARMONICS       20          /* Analisis hingga harmonik 20 */

/* ── Window Analisis ── */
#define ANALYSIS_CYCLES     4
#define ANALYSIS_SAMPLES    (ANALYSIS_CYCLES * SAMPLES_PER_CYCLE) /* 512 */

/* ── Batas IEEE 519-2014 (tegangan rendah <1kV) ── */
#define IEEE519_THD_VOLTAGE_LIMIT   5.0     /* % */
#define IEEE519_THD_CURRENT_LIMIT   8.0     /* % */

/* ── Return Codes ── */
#define PM_OK                0
#define PM_ERROR_NULL_PTR  -1
#define PM_ERROR_INVALID   -2
#define PM_ERROR_MEMORY    -3

/* ── Debug Macro ── */
#ifdef DEBUG
  #define PM_DEBUG(fmt, ...) \
    fprintf(stderr, "[DEBUG] %s:%d: " fmt "\n", \
            __FILE__, __LINE__, ##__VA_ARGS__)
#else
  #define PM_DEBUG(fmt, ...) /* disabled */
#endif

/* ── Guard terhadap division by zero ── */
#define PM_SAFE_DIV(a, b) ((fabs(b) < 1e-10) ? 0.0 : ((a) / (b)))

#endif /* COMMON_H */
