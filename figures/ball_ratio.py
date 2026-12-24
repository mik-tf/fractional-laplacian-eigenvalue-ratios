"""Theorem on the ball: the proved lower bound (1+2s/n) L(s)/U(s) for lambda2/lambda1
(solid) against the right side of (1) (dashed), for n = 2 and n = 4.
Floating-point drawing of explicit formulas: no part of a proof.
Writes ball_ratio.pdf and ball_ratio.png."""
import pathlib

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

SOLID, DASHED = "#1f4e79", "#b5651d"
HERE = pathlib.Path(__file__).resolve().parent
L = {2: [1, 0.320, 0.810], 4: [1, 1.126, 0.202, 0.024]}
A = {2: [-0.570, 0.910, -0.600], 4: [-0.700, 1.060, -0.830]}
TOP = {2: 3 / 5, 4: 1 / 3}


def poly(c, s):
    return sum(x * s**k for k, x in enumerate(c))


def upper(n, s):
    """Rayleigh quotient of (1-t)^s (1 + a P_1), in units of mu0(n)."""
    h = n // 2
    a, m1 = poly(A[n], s), (1 + s) * (h + s) / h

    def integral(c0, c1, c2, p):
        # integral of (c0 + c1 u + c2 u^2) u^p (1-u)^(h-1), u = 1-t, h = 1 or 2
        total = 0
        for k, c in enumerate((c0, c1, c2)):
            total = total + c * (1 / (p + k + 1) - (h == 2) / (p + k + 2))
        return total
    # P_1 = (s+1) - (s+1+h) u
    b0, b1 = 1 + a * (s + 1), -a * (s + 1 + h)
    d0, d1 = 1 + a * m1 * (s + 1), -a * m1 * (s + 1 + h)
    return (integral(b0 * d0, b0 * d1 + b1 * d0, b1 * d1, s)
            / integral(b0 * b0, 2 * b0 * b1, b1 * b1, 2 * s))


def curves(n):
    s = np.linspace(0, TOP[n], 400)
    return (s, (1 + 2 * s / n) * poly(L[n], s) / upper(n, s),
            1 + 4 * s * (n + 2 * s - 2) / n**2)


if __name__ == "__main__":
    plt.rcParams.update({"font.size": 10, "mathtext.fontset": "cm",
                         "font.family": "serif"})
    fig, axes = plt.subplots(1, 2, figsize=(6.6, 2.9))
    for ax, n, ticks, names in (
            (axes[0], 2, [0, 0.2, 0.4, 0.6], ["0", "0.2", "0.4", "0.6"]),
            (axes[1], 4, [0, 0.1, 0.2, 1 / 3], ["0", "0.1", "0.2", "1/3"])):
        s, low, rhs = curves(n)
        assert (low[1:] > rhs[1:]).all()
        ax.plot(s, low, color=SOLID, lw=1.6, clip_on=False, label=r"proved lower bound for $\lambda_2/\lambda_1$")
        ax.plot(s, rhs, color=DASHED, lw=1.6, clip_on=False, ls=(0, (4, 2.2)), label="right side of (1)")
        ax.set_title(f"$n={n}$", fontsize=13)
        ax.set_xlabel("order $s$")
        ax.set_xticks(ticks, names)
        ax.set_xlim(0, TOP[n])
        ax.set_ylim(1, None)
        for side in ("top", "right"):
            ax.spines[side].set_visible(False)
    handles, labels = axes[0].get_legend_handles_labels()
    fig.legend(handles, labels, loc="upper center", ncol=2, frameon=False)
    fig.tight_layout(rect=(0, 0, 1, 0.92), w_pad=2.5)
    fig.savefig(HERE / "ball_ratio.pdf", metadata={"CreationDate": None})
    fig.savefig(HERE / "ball_ratio.png", dpi=200)
    print("n=2, s=3/5:", curves(2)[1][-1], " n=4, s=1/3:", curves(4)[1][-1])
