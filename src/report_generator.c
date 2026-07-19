#include "report_generator.h"
#include <stdio.h>
int export_waveform_csv(const double* v_buf, const double* i_buf, uint32_t len, const char* filepath) {
    FILE* fp = fopen(filepath, "w");
    if (!fp) return -1;
    fprintf(fp, "sample_index,time_ms,voltage_v,current_a,inst_power_w\n");
    for (uint32_t n = 0; n < len; n++) {
        double t_ms = (double)n / (double)SAMPLE_RATE_HZ * 1000.0;
        fprintf(fp, "%u,%.4f,%.6f,%.6f,%.6f\n", n, t_ms, v_buf[n], i_buf[n], v_buf[n] * i_buf[n]);
    }
    fclose(fp);
    return 0;
}
void export_summary_csv(const Power_Result_t* results, const char** names, int count, const char* filepath) {
    FILE* fp = fopen(filepath, "w");
    if (!fp) return;
    fprintf(fp, "scenario,P_W,Q_VAR,S_VA,PF,phase_deg,pf_type,THD_V_pct,THD_I_pct\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "\"%s\",%.3f,%.3f,%.3f,%.4f,%.3f,%s,%.2f,%.2f\n",
                names[i], results[i].P_watt, results[i].Q_var, results[i].S_va,
                results[i].power_factor, results[i].phase_angle_deg, results[i].pf_type,
                results[i].THD_voltage_pct, results[i].THD_current_pct);
    }
    fclose(fp);
}
void print_summary_table(const Power_Result_t* results, const char** names, int count) {
    printf("\n╔═══════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║  POWER QUALITY SUMMARY — ALL SCENARIOS                                            ║\n");
    printf("╠══════════════════════╦═════════╦═════════╦═════════╦══════╦══════════╦════════╦════════╣\n");
    printf("║  Scenario            ║ P (W)   ║ Q (VAR) ║ S (VA)  ║  PF  ║  Type    ║ THD-V  ║ THD-I  ║\n");
    for (int i = 0; i < count; i++) {
        const char* flag = (results[i].THD_current_pct <= 8.0) ? "✓" : "✗";
        printf("║  %-20.20s║%8.1f ║%8.1f ║%8.1f ║%5.3f ║ %-8s ║%6.1f%%║%6.1f%%%s║\n",
               names[i], results[i].P_watt, results[i].Q_var, results[i].S_va,
               results[i].power_factor, results[i].pf_type, results[i].THD_voltage_pct,
               results[i].THD_current_pct, flag);
    }
    printf("╚══════════════════════╩═════════╩═════════╩═════════╩══════╩══════════╩════════╩════════╝\n");
}
