"""
animate_nn.py
イジングNNのスピン状態をネットワーク図でアニメーション表示
spins.csv と J.csv を読み込む
"""

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.animation as animation
import matplotlib.colors as mcolors

# --- データ読み込み ---
spins_df = pd.read_csv("spins.csv")
J_df     = pd.read_csv("J.csv")

N_INPUT  = 4
N_HIDDEN = 4
N_OUTPUT = 2
N_TOTAL  = N_INPUT + N_HIDDEN + N_OUTPUT

n_steps = len(spins_df)

# スピンデータをndarrayに変換 shape: (n_steps, N_TOTAL)
spin_data = spins_df[[f"s{i}" for i in range(N_TOTAL)]].values

# 結合重みを辞書に
J = {}
for _, row in J_df.iterrows():
    i, j, w = int(row["i"]), int(row["j"]), row["J"]
    J[(i, j)] = w
    J[(j, i)] = w

# --- ノード座標（層ごとに縦に並べる） ---
def make_positions():
    pos = {}
    layers = [
        ("input",  range(0, N_INPUT)),
        ("hidden", range(N_INPUT, N_INPUT + N_HIDDEN)),
        ("output", range(N_INPUT + N_HIDDEN, N_TOTAL)),
    ]
    x_coords = {"input": 0.0, "hidden": 1.0, "output": 2.0}
    for name, indices in layers:
        indices = list(indices)
        n = len(indices)
        for k, idx in enumerate(indices):
            y = (k - (n - 1) / 2.0)
            pos[idx] = (x_coords[name], y)
    return pos

pos = make_positions()

# ノードラベル
labels = {}
for i in range(N_INPUT):
    labels[i] = f"in{i}"
for i in range(N_HIDDEN):
    labels[N_INPUT + i] = f"h{i}"
labels[N_INPUT + N_HIDDEN]     = "L"
labels[N_INPUT + N_HIDDEN + 1] = "R"

# --- 描画設定 ---
fig, ax = plt.subplots(figsize=(8, 6))
ax.set_xlim(-0.4, 2.4)
ax.set_ylim(-2.5, 2.5)
ax.set_aspect("equal")
ax.axis("off")
ax.set_title("Ising NN - Spin State", fontsize=13)

# 層ラベル
for name, x in zip(["Input", "Hidden", "Output"], [0.0, 1.0, 2.0]):
    ax.text(x, 2.3, name, ha="center", va="center", fontsize=10, color="gray")

# エッジの描画（重みで色・太さを設定、固定）
edge_artists = []
for (i, j), w in J.items():
    if i >= j:
        continue
    xi, yi = pos[i]
    xj, yj = pos[j]
    color = "tomato" if w > 0 else "steelblue"
    lw    = abs(w) * 2.5
    line, = ax.plot([xi, xj], [yi, yj], color=color, lw=lw, alpha=0.5, zorder=1)
    edge_artists.append(line)

# ノードの描画（スピンで色が変わる）
node_artists = []
text_artists = []
for i in range(N_TOTAL):
    x, y = pos[i]
    circle = plt.Circle((x, y), 0.18, color="white", ec="black", lw=1.5, zorder=2)
    ax.add_patch(circle)
    node_artists.append(circle)
    txt = ax.text(x, y, labels[i], ha="center", va="center", fontsize=8, zorder=3)
    text_artists.append(txt)

# ステップ表示
step_text = ax.text(1.0, -2.3, "step: 0", ha="center", va="center", fontsize=11)

# 凡例
ax.plot([], [], color="tomato",    lw=2, label="J > 0 (ferromagnetic)")
ax.plot([], [], color="steelblue", lw=2, label="J < 0 (antiferromagnetic)")
ax.scatter([], [], c="gold",  s=100, label="spin +1")
ax.scatter([], [], c="slategray", s=100, label="spin -1")
ax.legend(loc="lower right", fontsize=8)

def update(frame):
    spins = spin_data[frame]
    for i, circle in enumerate(node_artists):
        circle.set_facecolor("gold" if spins[i] == 1 else "slategray")
    step_text.set_text(f"step: {frame}")
    return node_artists + [step_text]

ani = animation.FuncAnimation(
    fig, update,
    frames=n_steps,
    interval=50,   # ms
    blit=True
)

# ani.save("brain_anim.gif", writer="pillow", fps=20)
ani.save('brain_simulation.mp4', writer='ffmpeg', fps=20, extra_args=['-vcodec', 'libx264'])
print("brain.gif を保存しました")
plt.close()
