"""

python heat_mag_plot.py heat_mag.csv

plot_critical.py
Plot specific heat C and susceptibility X vs temperature T from heat_mag.csv
Output: heat_mag.pdf
"""

import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.backends.backend_pdf as pdf_backend

df = pd.read_csv("heat_mag.csv")

T = df["T"]
C = df["C"]
X = df["X"]

T_c_C = T[C.idxmax()]
T_c_X = T[X.idxmax()]

fig, ax1 = plt.subplots(figsize=(7, 5))

ax2 = ax1.twinx()

ax1.plot(T, C, color="tomato", lw=2, marker="o", ms=4, label=f"Specific Heat $C$ ($T_c$={T_c_C:.2f})")
ax1.axvline(T_c_C, color="tomato", lw=1, ls="--")
ax1.set_ylabel("Specific Heat $C$", fontsize=12, color="tomato")
ax1.tick_params(axis="y", colors="tomato")
ax1.set_ylim(0, 0.5)  

ax2.plot(T, X, color="steelblue", lw=2, marker="o", ms=4, label=f"Susceptibility $\\chi$ ($T_c$={T_c_X:.2f})")
ax2.axvline(T_c_X, color="steelblue", lw=1, ls="--")
ax2.set_ylabel("Susceptibility $\\chi$", fontsize=12, color="steelblue")
ax2.tick_params(axis="y", colors="steelblue")
ax2.set_ylim(0, 0.5)

ax1.set_xlabel("Temperature $T$", fontsize=12)
ax1.grid(alpha=0.3)

lines1, labels1 = ax1.get_legend_handles_labels()
lines2, labels2 = ax2.get_legend_handles_labels()
ax1.legend(lines1 + lines2, labels1 + labels2, fontsize=10)

fig.suptitle("Ising NN: Specific Heat and Susceptibility", fontsize=13)
plt.tight_layout()

with pdf_backend.PdfPages("heat_mag.pdf") as pdf:
    pdf.savefig(fig)

print("Saved heat_mag.pdf")
plt.close()



