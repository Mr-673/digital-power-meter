#include "power_calculator.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
static double calc_rms(const double* b, uint32_t len) { double s = 0; for(uint32_t n=0; n<len; n++) s += (b[n]*b[n]); return sqrt(s/len); }
static double calc_peak(const double* b, uint32_t len) { double p = 0; for(uint32_t n=0; n<len; n++) if(fabs(b[n])>p) p=fabs(b[n]); return p; }
void calc_full_result(const double* v, const double* i, uint32_t len, Power_Result_t* out) {
    out->V_rms = calc_rms(v, len); out->V_peak = calc_peak(v, len);
    out->I_rms = calc_rms(i, len); out->I_peak = calc_peak(i, len);
    double p_sum = 0; for(uint32_t n=0; n<len; n++) p_sum += (v[n]*i[n]);
    out->P_watt = p_sum / len;
    out->S_va = out->V_rms * out->I_rms;
    out->Q_var = sqrt(fabs((out->S_va * out->S_va) - (out->P_watt * out->P_watt)));
    out->power_factor = (out->S_va > 1e-9) ? fabs(out->P_watt/out->S_va) : 1.0;
    strcpy(out->pf_type, "UNITY");
}
void print_power_dashboard(const Power_Result_t* res, const char* label) {
    printf("\n=== %s ===\n", label);
    printf("P: %.2f W | PF: %.3f\n", res->P_watt, res->power_factor);
}
void export_result_txt(const Power_Result_t* res, const char* label, const char* filepath, bool append) {
    FILE* fp = fopen(filepath, append ? "a" : "w");
    if (fp) { fprintf(fp, "%s: %.2f W\n", label, res->P_watt); fclose(fp); }
}
