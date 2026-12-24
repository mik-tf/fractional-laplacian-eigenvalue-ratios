"""The nine certified universal bounds (filled circles) and the right side of (1)
(open squares), for s = 5/2, 3, 4 and n = 2, 3, 4.
Drawing of the exact table values: no part of a proof.
Writes universal_bounds.pdf and universal_bounds.png."""
import pathlib
from fractions import Fraction as F

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

SOLID, OPEN = "#1f4e79", "#b5651d"
HERE = pathlib.Path(__file__).resolve().parent
ROWS = [(F(5, 2), 2, F(733, 108)), (F(5, 2), 3, F(1583, 333)), (F(5, 2), 4, F(5952, 1577)),
        (F(3), 2, F(1274, 149)), (F(3), 3, F(301, 51)), (F(3), 4, F(613, 133)),
        (F(4), 2, F(3489, 289)), (F(4), 3, F(2283, 283)), (F(4), 4, F(11953, 1953))]

if __name__ == "__main__":
    plt.rcParams.update({"font.size": 10, "mathtext.fontset": "cm",
                         "font.family": "serif"})
    fig, ax = plt.subplots(figsize=(6.2, 3.3))
    ys, names = [], []
    for i, (s, n, new) in enumerate(ROWS):
        old = 1 + 4 * s * (n + 2 * s - 2) / n**2
        y = -(i + 0.7 * (i // 3))
        ys.append(y)
        names.append(f"$s={s}$, $n={n}$")
        ax.plot([float(new), float(old)], [y, y], color="#9a9a9a", lw=0.9, zorder=1)
        ax.plot(float(new), y, "o", color=SOLID, ms=6, zorder=2,
                label="certified bound" if i == 0 else None)
        ax.plot(float(old), y, "s", mfc="white", mec=OPEN, mew=1.4, ms=6, zorder=2,
                label="right side of (1)" if i == 0 else None)
    ax.set_xscale("log")
    ax.set_xticks([4, 6, 10, 20, 30], ["4", "6", "10", "20", "30"])
    ax.minorticks_off()
    ax.set_xlim(3.3, 38)
    ax.set_yticks(ys, names)
    ax.tick_params(axis="y", length=0)
    ax.set_xlabel(r"upper bound for $\lambda_2/\lambda_1$ (logarithmic scale)")
    for side in ("top", "right", "left"):
        ax.spines[side].set_visible(False)
    fig.legend(loc="upper center", ncol=2, frameon=False)
    fig.tight_layout(rect=(0, 0, 1, 0.93))
    fig.savefig(HERE / "universal_bounds.pdf", metadata={"CreationDate": None})
    fig.savefig(HERE / "universal_bounds.png", dpi=200)
