/* ================================================================
 * signal_generator.c
 * ================================================================ */

#include "signal_generator.h"

/* ── Nama beban untuk display output ── */
const char* LOAD_TYPE_NAMES[LOAD_TYPE_COUNT] = {
    "Pure Resistive (Lamp/Heater)",
    "Inductive PF=0.7 (Motor)",
    "Inductive PF=0.5 (Motor Underload)",
    "Capacitive PF=0.8 (Capacitor Bank)",
    "Non-Linear Rectifier (PC PSU/Charger)",
    "VFD Drive (Inverter Motor)"
};

/* ── Fungsi helper internal ── */
static void set_harmonic(Signal_Profile_t* prof,
                          uint8_t           idx,
                          uint8_t           order,
                          double            amp_pct,
                          double            phase_deg) {
    prof->harmonics[idx].order         = order;
    prof->harmonics[idx].amplitude_pct = amp_pct;
    prof->harmonics[idx].phase_deg     = phase_deg;
}

/* ── Inisialisasi profil beban standar ── */
int signal_init_load(Signal_Profile_t* v_prof,
                      Signal_Profile_t* i_prof,
                      Load_Type_t       load_type,
                      double            v_amplitude,
                      double            i_amplitude) {

    /* Validasi pointer */
    if (!v_prof || !i_prof) return PM_ERROR_NULL_PTR;
    if (load_type >= LOAD_TYPE_COUNT) return PM_ERROR_INVALID;

    /* Reset kedua profil */
    memset(v_prof, 0, sizeof(Signal_Profile_t));
    memset(i_prof, 0, sizeof(Signal_Profile_t));

    /* Tegangan PLN — selalu referensi fasa 0° */
    /* Pada jaringan nyata, tegangan mendekati sinusoidal murni */
    v_prof->fundamental_amplitude = v_amplitude;
    v_prof->phase_offset_deg      = 0.0;
    v_prof->dc_offset             = 0.0;
    v_prof->num_harmonics         = 0;

    /* Tambahkan sedikit harmonik ke tegangan — */
    /* mencerminkan kondisi jaringan PLN nyata (THD-V ≈ 2-3%) */
    v_prof->num_harmonics = 2;
    set_harmonic(v_prof, 0, 5, 2.0, 0.0);   /* H5: 2% */
    set_harmonic(v_prof, 1, 7, 1.0, 0.0);   /* H7: 1% */

    /* Setup profil arus berdasarkan tipe beban */
    i_prof->fundamental_amplitude = i_amplitude;
    i_prof->dc_offset             = 0.0;

    switch (load_type) {

        case LOAD_PURE_RESISTIVE:
            /* Arus sefasa tegangan — PF teoritis = 1.000 */
            i_prof->phase_offset_deg = 0.0;
            i_prof->num_harmonics    = 0;
            break;

        case LOAD_INDUCTIVE_PF07:
            /* arccos(0.7) = 45.573° — arus tertinggal */
            i_prof->phase_offset_deg = -45.573;
            i_prof->num_harmonics    = 2;
            set_harmonic(i_prof, 0, 3, 5.0,  0.0);
            set_harmonic(i_prof, 1, 5, 2.0,  0.0);
            break;

        case LOAD_INDUCTIVE_PF05:
            /* arccos(0.5) = 60.0° — arus tertinggal */
            i_prof->phase_offset_deg = -60.0;
            i_prof->num_harmonics    = 1;
            set_harmonic(i_prof, 0, 3, 3.0, 0.0);
            break;

        case LOAD_CAPACITIVE_PF08:
            /* arccos(0.8) = 36.87° — arus mendahului */
            i_prof->phase_offset_deg = +36.87;
            i_prof->num_harmonics    = 0;
            break;

        case LOAD_NONLINEAR_RECTIFIER:
            /* Full-wave rectifier — THD arus sangat tinggi */
            /* Hanya harmonik ganjil karena simetri setengah gelombang */
            i_prof->phase_offset_deg = -10.0;
            i_prof->num_harmonics    = 6;
            set_harmonic(i_prof, 0,  3, 75.0, 180.0);
            set_harmonic(i_prof, 1,  5, 45.0,   0.0);
            set_harmonic(i_prof, 2,  7, 25.0, 180.0);
            set_harmonic(i_prof, 3,  9, 15.0,   0.0);
            set_harmonic(i_prof, 4, 11,  8.0, 180.0);
            set_harmonic(i_prof, 5, 13,  5.0,   0.0);
            break;

        case LOAD_VFD_DRIVE:
            /* Variable Frequency Drive */
            /* Harmonik karakteristik: 5, 7, 11, 13 (6-pulse converter) */
            i_prof->phase_offset_deg = -25.0;
            i_prof->num_harmonics    = 4;
            set_harmonic(i_prof, 0,  5, 35.0, 180.0);
            set_harmonic(i_prof, 1,  7, 12.0,   0.0);
            set_harmonic(i_prof, 2, 11,  5.0, 180.0);
            set_harmonic(i_prof, 3, 13,  3.0,   0.0);
            break;

        default:
            return PM_ERROR_INVALID;
    }

    return PM_OK;
}

/* ── Sampling sinyal pada index ke-n ──
 * Evaluasi Deret Fourier pada titik diskrit                        */
double signal_sample_at(const Signal_Profile_t* prof,
                         uint32_t                sample_idx) {

    if (!prof) return 0.0;

    double omega = PM_TWO_PI * GRID_FREQ_HZ;
    double t     = (double)sample_idx / (double)SAMPLE_RATE_HZ;
    double phi0  = prof->phase_offset_deg * PM_PI / 180.0;

    /* Komponen fundamental */
    double value = prof->fundamental_amplitude * sin(omega * t + phi0);

    /* Superposisi komponen harmonik */
    for (uint8_t h = 0; h < prof->num_harmonics; h++) {
        double h_amp   = prof->fundamental_amplitude
                         * (prof->harmonics[h].amplitude_pct / 100.0);
        double h_omega = omega * (double)prof->harmonics[h].order;
        double h_phi   = prof->harmonics[h].phase_deg * PM_PI / 180.0;

        value += h_amp * sin(h_omega * t + phi0 + h_phi);
    }

    return value + prof->dc_offset;
}

/* ── Isi buffer dengan N sampel ── */
int signal_fill_buffer(const Signal_Profile_t* prof,
                        double*                 buffer,
                        uint32_t                num_samples) {

    if (!prof || !buffer) return PM_ERROR_NULL_PTR;

    for (uint32_t n = 0; n < num_samples; n++) {
        buffer[n] = signal_sample_at(prof, n);
    }

    return PM_OK;
}

/* ── Hitung nilai peak sinyal (teoritis) ── */
double signal_get_peak(const Signal_Profile_t* prof) {
    if (!prof) return 0.0;

    /* Estimasi: fundamental peak + semua harmonik peak */
    double peak = prof->fundamental_amplitude;
    for (uint8_t h = 0; h < prof->num_harmonics; h++) {
        peak += prof->fundamental_amplitude
                * (prof->harmonics[h].amplitude_pct / 100.0);
    }
    return peak;
}

/* ── Hitung THD teoritis dari profil ── */
double signal_get_thd_theoretical(const Signal_Profile_t* prof) {
    if (!prof) return 0.0;

    double sum_sq = 0.0;
    for (uint8_t h = 0; h < prof->num_harmonics; h++) {
        double rel = prof->harmonics[h].amplitude_pct / 100.0;
        sum_sq += rel * rel;
    }
    return sqrt(sum_sq) * 100.0;
}
