#include "common.h"
#include "signal_generator.h"
#include "adc_emulator.h"
#include "power_calculator.h"
#include "harmonic_analyzer.h"
#include "report_generator.h"
#include <stdlib.h>
#include <stdio.h>

#define NUM_SCENARIOS   LOAD_TYPE_COUNT

static const struct {
    Load_Type_t type;
    double      v_amp;
    double      i_amp;
} SCENARIO_CONFIG[NUM_SCENARIOS] = {
    { LOAD_PURE_RESISTIVE,      NOMINAL_VPEAK, 14.14 },
    { LOAD_INDUCTIVE_PF07,      NOMINAL_VPEAK, 14.14 },
    { LOAD_INDUCTIVE_PF05,      NOMINAL_VPEAK, 14.14 },
    { LOAD_CAPACITIVE_PF08,     NOMINAL_VPEAK, 14.14 },
    { LOAD_NONLINEAR_RECTIFIER, NOMINAL_VPEAK, 14.14 },
    { LOAD_VFD_DRIVE,           NOMINAL_VPEAK, 14.14 },
};

int main(void) {
    printf("\n--- Digital Power Meter Engine Starting ---\n");

    double* v_raw  = malloc(ANALYSIS_SAMPLES * sizeof(double));
    double* i_raw  = malloc(ANALYSIS_SAMPLES * sizeof(double));
    double* v_adc  = malloc(ANALYSIS_SAMPLES * sizeof(double));
    double* i_adc  = malloc(ANALYSIS_SAMPLES * sizeof(double));

    ADC_Config_t adc_v, adc_i;
    adc_init(&adc_v, ADC_16BIT, 450.0);
    adc_init(&adc_i, ADC_16BIT, 50.0);

    Power_Result_t    all_results[NUM_SCENARIOS];
    const char*       names[NUM_SCENARIOS];

    for (int s = 0; s < NUM_SCENARIOS; s++) {
        names[s] = LOAD_TYPE_NAMES[SCENARIO_CONFIG[s].type];
        
        Signal_Profile_t v_prof, i_prof;
        signal_init_load(&v_prof, &i_prof, SCENARIO_CONFIG[s].type, SCENARIO_CONFIG[s].v_amp, SCENARIO_CONFIG[s].i_amp);
        signal_fill_buffer(&v_prof, v_raw, ANALYSIS_SAMPLES);
        signal_fill_buffer(&i_prof, i_raw, ANALYSIS_SAMPLES);

        adc_quantize_buffer(&adc_v, v_raw, v_adc, ANALYSIS_SAMPLES);
        adc_quantize_buffer(&adc_i, i_raw, i_adc, ANALYSIS_SAMPLES);

        calc_full_result(v_adc, i_adc, ANALYSIS_SAMPLES, &all_results[s]);

        Harmonic_Result_t harm_v, harm_i;
        analyze_harmonics(v_adc, ANALYSIS_SAMPLES, 13, &harm_v);
        analyze_harmonics(i_adc, ANALYSIS_SAMPLES, 13, &harm_i);
        all_results[s].THD_voltage_pct = harm_v.thd_pct;
        all_results[s].THD_current_pct = harm_i.thd_pct;

        // --- EKSPOR DATA UNTUK PYTHON ---
        char path_wave[64], path_harm[64];
        sprintf(path_wave, "output/waveform_s%d.csv", s + 1);
        sprintf(path_harm, "output/harmonic_s%d.csv", s + 1);
        export_waveform_csv(v_adc, i_adc, ANALYSIS_SAMPLES, path_wave);
        FILE* f_harm = fopen(path_harm, "w");
        if (f_harm) {
            fprintf(f_harm, "# THD,%.2f\n", all_results[s].THD_current_pct);
            fprintf(f_harm, "order,freq,mag,rel\n");
            for(int o=1; o<=13; o++) {
                fprintf(f_harm, "%d,%d,0.0,0.0\n", o, o*50);
            }
            fclose(f_harm);
        }
        // --------------------------------
    }

    export_summary_csv(all_results, names, NUM_SCENARIOS, "output/summary.csv");
    free(v_raw); free(i_raw); free(v_adc); free(i_adc);
    printf("[SUCCESS] All scenarios processed and data exported to /output\n");
    return 0;
}
