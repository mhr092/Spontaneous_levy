"""
plot_trajectory.py
Plot agent trajectory from trajectory.csv
Output: trajectory.pdf
"""

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import matplotlib.backends.backend_pdf as pdf_backend
from matplotlib.collections import LineCollection

df = pd.read_csv("trajectory.csv")

x = df["x"].values
y = df["y"].values
n = len(df)

fig, ax = plt.subplots(figsize=(6, 6))

# 軌跡を時間でグラデーション表示
points   = np.array([x, y]).T.reshape(-1, 1, 2)
segments = np.concatenate([points[:-1], points[1:]], axis=1)
norm     = plt.Normalize(0, n)
lc       = LineCollection(segments, cmap="viridis", norm=norm, lw=0.8, alpha=0.8)
lc.set_array(np.arange(n))
ax.add_collection(lc)

# 開始・終了点
ax.scatter(x[0],  y[0],  color="green", s=10, zorder=5, label="Start")
ax.scatter(x[-1], y[-1], color="red",   s=10, zorder=5, label="End")

plt.colorbar(lc, ax=ax, label="Step")
ax.set_xlim(-500-200, 500+200)
ax.set_ylim(-500-200, 500+200)
ax.set_aspect("equal")
ax.set_xlabel("x", fontsize=12)
ax.set_ylabel("y", fontsize=12)
ax.set_title("Agent Trajectory (Spontaneous Dynamics)", fontsize=12)
ax.legend(fontsize=10)
ax.grid(alpha=0.3)

plt.tight_layout()
with pdf_backend.PdfPages("trajectory.pdf") as pdf:
    pdf.savefig(fig)

print("Saved trajectory.pdf")
plt.close()