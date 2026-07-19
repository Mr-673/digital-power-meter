#ifndef POWER_CALCULATOR_H
#define POWER_CALCULATOR_H
#include "common.h"
#include <stdbool.h>
typedef struct {
    double V_rms, V_peak, I_rms, I_peak, P_watt, S_va, Q_var;
    double power_factor, phase_angle_deg;
    char   pf_type[16];
    double THD_voltage_pct, THD_current_pct;
} Power_Result_t;
void   calc_full_result(const double* v_buf, const double* i_buf, uint32_t len, Power_Result_t* out);
void   print_power_dashboard(const Power_Result_t* res, const char* label);
void   export_result_txt(const Power_Result_t* res, const char* label, const char* filepath, bool append);
#endif
