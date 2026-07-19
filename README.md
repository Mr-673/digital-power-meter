# Digital Power Meter Simulation Engine

Simulasi perangkat pengukur daya listrik digital berbasis bahasa C yang dirancang untuk emulasi sinyal, perhitungan parameter kelistrikan, serta analisis harmonisa sistem tenaga listrik.

## Fitur Utama
- **ADC Emulator**: Emulasi proses *sampling* sinyal tegangan dan arus analog menjadi data digital.
- **Power Calculator**: Perhitungan parameter daya aktif ($P$), daya reaktif ($Q$), daya semu ($S$), dan faktor daya (*power factor*).
- **Harmonic Analyzer**: Analisis kandungan harmonisa pada sinyal gelombang listrik.
- **Report & Visualization**: Pembangkitan laporan otomatis serta skrip visualisasi grafik berbasis Python.

##  Struktur Direktori
```text
digital_power_meter/
├── src/                 # Kode sumber utama (C source & header files)
├── tests/               # Modul pengujian sistem
├── docs/                # Dokumentasi dan skrip visualisasi data (plot_results.py)
├── output/              # Hasil keluaran grafik (*heatmap* dan *waveforms*)
└── Makefile             # Konfigurasi kompilasi otomatis
