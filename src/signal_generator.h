/* ================================================================
 * signal_generator.h
 * Modul pembangkit sinyal tegangan dan arus sintetis
 * ================================================================ */

#ifndef SIGNAL_GENERATOR_H
#define SIGNAL_GENERATOR_H

#include "common.h"

/* ── Struktur satu komponen harmonik ── */
typedef struct {
    uint8_t  order;             /* Orde: 1=50Hz, 3=150Hz, dst     */
    double   amplitude_pct;     /* Amplitudo relatif terhadap H1  */
    double   phase_deg;         /* Sudut fasa [derajat]           */
} Harmonic_t;

/* ── Profil sinyal lengkap (V atau I) ── */
typedef struct {
    double   fundamental_amplitude;
    double   phase_offset_deg;
    double   dc_offset;
    Harmonic_t harmonics[MAX_HARMONICS];
    uint8_t   num_harmonics;
} Signal_Profile_t;

/* ── Tipe profil beban standar ── */
typedef enum {
    LOAD_PURE_RESISTIVE      = 0,
    LOAD_INDUCTIVE_PF07      = 1,
    LOAD_INDUCTIVE_PF05      = 2,
    LOAD_CAPACITIVE_PF08     = 3,
    LOAD_NONLINEAR_RECTIFIER = 4,
    LOAD_VFD_DRIVE           = 5,
    LOAD_TYPE_COUNT          = 6
} Load_Type_t;

/* ── Nama tipe beban (untuk display) ── */
extern const char* LOAD_TYPE_NAMES[LOAD_TYPE_COUNT];

/* ── Prototype fungsi ── */
int    signal_init_load    (Signal_Profile_t* v_prof,
                            Signal_Profile_t* i_prof,
                            Load_Type_t       load_type,
                            double            v_amplitude,
                            double            i_amplitude);

double signal_sample_at    (const Signal_Profile_t* prof,
                            uint32_t                sample_idx);

int    signal_fill_buffer  (const Signal_Profile_t* prof,
                            double*                 buffer,
                            uint32_t                num_samples);

double signal_get_peak     (const Signal_Profile_t* prof);
double signal_get_thd_theoretical(const Signal_Profile_t* prof);

#endif /* SIGNAL_GENERATOR_H */
