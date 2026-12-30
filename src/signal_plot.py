import csv
from pathlib import Path
import matplotlib.pyplot as plt

project_root = Path(__file__).resolve().parent.parent
csv_path = project_root / "Complex_Signal_Data.csv"
results_dir = project_root / "results"
results_dir.mkdir(exist_ok=True)

t, I, Q = [], [], []

with open(csv_path, "r") as f:
    reader = csv.DictReader(f)
    for row in reader:
        t.append(float(row["t"]))
        I.append(float(row["I"]))
        Q.append(float(row["Q"]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 4))

# 1. Time-domain I/Q waveforms
ax1.plot(t, I, label="I (Cosine)")
ax1.plot(t, Q, label="Q (Sine)")
ax1.set_title("Time-Domain IQ Signal")
ax1.set_xlabel("Time (s)")
ax1.set_ylabel("Amplitude")
ax1.grid(True)
ax1.legend()

# 2. IQ Constellation 
ax2.plot(I, Q, "o-", markersize=3)
ax2.set_title("IQ Constellation")
ax2.set_xlabel("In-Phase (I)")
ax2.set_ylabel("Quadrature (Q)")
ax2.set_aspect("equal")
ax2.grid(True)

plt.tight_layout()
plt.savefig(results_dir / "iq_plot.png", dpi=150)
plt.show()