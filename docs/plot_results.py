import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

# Konfigurasi style
plt.rcParams.update({'font.family': 'monospace', 'font.size': 10})
OUTPUT_DIR = "output"
SCENARIO_NAMES = ["Resistive", "Inductive PF=0.7", "Inductive PF=0.5", "Capacitive PF=0.8", "Rectifier (PSU)", "VFD Drive"]

def plot_waveforms():
    configs = [("output/waveform_s1.csv", "Pure Resistive", "s1"), ("output/waveform_s5.csv", "Non-Linear Rectifier", "s5")]
    fig, axes = plt.subplots(2, 1, figsize=(10, 6))
    for ax, (filepath, title, _) in zip(axes, configs):
        if not os.path.exists(filepath): continue
        df = pd.read_csv(filepath)
        ax2 = ax.twinx()
        ax.plot(df['time_ms'], df['voltage_v'], 'b-', label='Voltage')
        ax2.plot(df['time_ms'], df['current_a'], 'r--', label='Current')
        ax.set_title(title); ax.grid(True, alpha=0.3)
    plt.tight_layout(); plt.savefig("output/plot_waveforms.png"); plt.show()

def plot_summary_heatmap():
    filepath = "output/summary.csv"
    if not os.path.exists(filepath): return
    df = pd.read_csv(filepath)
    metrics = {'P (W)': df['P_W'].values, 'PF': df['PF'].values, 'THD-I (%)': df['THD_I_pct'].values}
    fig, axes = plt.subplots(1, 3, figsize=(12, 5))
    for ax, (label, values) in zip(axes, metrics.items()):
        ax.imshow(values.reshape(-1, 1), cmap='Blues', aspect='auto')
        ax.set_title(label)
    plt.tight_layout(); plt.savefig("output/plot_heatmap.png"); plt.show()

if __name__ == "__main__":
    os.makedirs(OUTPUT_DIR, exist_ok=True)
    plot_waveforms()
    plot_summary_heatmap()
    print("[SUCCESS] Visualizations saved to output/")
