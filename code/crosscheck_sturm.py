#!/usr/bin/env python3
"""Exact recheck of the certified inequalities, by root counts instead of intervals.

The interval program eig_ratio_certifier.c encloses values on small cells in
integer arithmetic.  This script checks the same inequalities another way: each
one is rewritten as the positivity of a polynomial with rational coefficients,
and the real roots of that polynomial are counted exactly (SymPy, no floating
point).  It shares no code with the C program.

  part 1  the nine bounds E(beta) >= E0 : p > 0 and G > 0 on [0, infinity)
  part 2  inequality (9) on the full ranges of s
  part 3  inequality (8) at each order s listed in Table 3
  part 4  altered inputs, which must be rejected
"""
import math
import sys
from fractions import Fraction

from sympy import Poly, Rational as Q, cancel, factorial, fraction, rf, symbols, together

r, s, t = symbols("r s t")
failures = 0


def report(ok, text):
    global failures
    failures += not ok
    print(("ok    " if ok else "FAIL  ") + text)


def positive(expr, x, lo, hi=None):
    """True exactly when the polynomial is > 0 on [lo, hi] ([lo, oo) if hi is None)."""
    f = Poly(expr, x, domain="QQ")
    if f.is_zero or f.eval(lo) <= 0:
        return False
    return f.count_roots(lo, hi) == 0


def six(value, up):
    """Six decimals, rounded up or down."""
    v = Fraction(int(value.p), int(value.q)) * 10**6
    n = math.ceil(v) if up else math.floor(v)
    return "%d.%06d" % divmod(n, 10**6)


# ---------------------------------------------------------------- part 1
def even(coeffs, unit):
    return sum(Q(c, unit) * r**(2 * k) for k, c in enumerate(coeffs))


def full(coeffs, unit):
    return sum(Q(c, unit) * r**k for k, c in enumerate(coeffs))


M = 10**6
ROWS = [  # order, n, beta, E0, p
    (Q(5, 2), 2, Q(16, 10), Q(135, 100), full([M, 0, -360180, 432687, -174715, 31774, -26002, 8317], M)),
    (Q(5, 2), 3, Q(18, 10), Q(222, 100), full([M, 0, -401109, 461914, -200378, 45857, -27635, 7833], M)),
    (Q(5, 2), 4, Q(19, 10), Q(332, 100), full([M, 0, -444538, 456041, -169393, 15602, -12386, 5152], M)),
    (Q(3), 2, Q(16, 10), Q(149, 100), even([100000, -77346, 48228, -22165, 6821, -1215, 94], 10**5)),
    (Q(3), 3, Q(18, 10), Q(238, 100), even([100000, -84756, 53182, -23688, 6899, -1149, 83], 10**5)),
    (Q(3), 4, Q(19, 10), Q(350, 100), even([100000, -91384, 57977, -25487, 7247, -1175, 82], 10**5)),
    (Q(4), 2, Q(17, 10), Q(170, 100), even([M, -178065, 230235, -66687, 21878, -11377, 1789], M)),
    (Q(4), 3, Q(18, 10), Q(283, 100), even([M, -225616, 242358, -78112, 25470, -11222, 1690], M)),
    (Q(4), 4, Q(18, 10), Q(434, 100), even([M, -294311, 250336, -85336, 23248, -8797, 1326], M)),
]


def slope(order, beta):
    """q'(r) for the trial function p exp(-q)."""
    return {Q(5, 2): r**2, Q(3): r**3 - beta * r / 2, Q(4): r / 2 + r**3}[order]


def defect(order, n, beta, e0, p):
    """G = exp(q) (-Delta + r^(2s) - beta r^(2s-2) - E0) (p exp(-q)), a polynomial in r."""
    dq = slope(order, beta)
    g = (-p.diff(r, 2) + 2 * dq * p.diff(r) + (dq.diff(r) - dq**2) * p
         - (n - 1) * cancel((p.diff(r) - dq * p) / r)
         + (r**(2 * order) - beta * r**(2 * order - 2) - e0) * p)
    return g.expand()


def bound(order, n, beta, e0):
    return 1 + order * (2 * order + n - 2) / (beta * e0)


def row_ok(row):
    order, n, beta, e0, p = row
    return positive(p, r, 0) and positive(defect(*row), r, 0)


print("part 1: p > 0 and G > 0 for all r >= 0")
for row in ROWS:
    order, n, beta, e0, p = row
    b = bound(order, n, beta, e0)
    report(row_ok(row), "s=%s n=%d beta=%s E(beta)>=%s  lambda2/lambda1 <= %s <= %s"
           % (order, n, beta, e0, b, six(b, True)))


# ---------------------------------------------------------------- parts 2, 3
BALL = {
    2: dict(top=Q(3, 5), J=6,
            L=1 + Q(320, 1000) * s + Q(810, 1000) * s**2,
            a=-Q(570, 1000) + Q(910, 1000) * s - Q(600, 1000) * s**2,
            c=[Q(1),
               -Q(850, 1000) + Q(1660, 1000) * s - Q(1240, 1000) * s**2,
               Q(140, 1000) - Q(500, 1000) * s + Q(490, 1000) * s**2],
            orders=[Q(3, 5), Q(1, 2), Q(1, 3), Q(1, 4), Q(1, 10)]),
    4: dict(top=Q(1, 3), J=16,
            L=1 + Q(1126, 1000) * s + Q(202, 1000) * s**2 + Q(24, 1000) * s**3,
            a=-Q(700, 1000) + Q(1060, 1000) * s - Q(830, 1000) * s**2,
            c=[Q(1),
               -Q(760, 1000) + Q(456, 1000) * s + Q(2610, 1000) * s**2 - Q(5000, 1000) * s**3,
               Q(71, 1000) + Q(158, 1000) * s - Q(1676, 1000) * s**2 + Q(2706, 1000) * s**3,
               Q(1, 1000) - Q(96, 1000) * s + Q(524, 1000) * s**2 - Q(783, 1000) * s**3],
            orders=[Q(1, 3), Q(1, 4), Q(1, 5), Q(1, 10)]),
}


def P(k, h, order):
    """k! times the Jacobi polynomial P_k^(order, h-1)(2t-1), as a sum in 1-t."""
    total = 0
    for i in range(k + 1):
        total += ((-1)**i * factorial(k) / (factorial(i) * factorial(k - i))
                  * rf(k + order + h, i) * rf(order + 1 + i, k - i) * (1 - t)**i)
    return total.expand()


def m(k, h, order):
    return rf(1 + order, k) * rf(h + order, k) / (factorial(k) * rf(h, k))


def integral(poly, power):
    """Integral over 0 < t < 1 of poly(t) (1-t)^power."""
    total = 0
    for (k,), c in Poly(poly, t).terms():
        total += c * factorial(k) / rf(power + 1, k + 1)
    return total


def upper(n):
    d, h = BALL[n], n // 2
    f, a = P(1, h, s), d["a"]
    weight = t**(h - 1)
    top = integral(((1 + a * f) * (1 + a * m(1, h, s) * f) * weight).expand(), s)
    bottom = integral(((1 + a * f)**2 * weight).expand(), 2 * s)
    return cancel(together(top / bottom))


def right_side(n):
    return 1 + 4 * s * (n + 2 * s - 2) / Q(n)**2


print("part 2: (1+2s/n) L(s) > (1+4s(n+2s-2)/n^2) U(s) for all 0 < s <= s_n")
U = {n: upper(n) for n in BALL}


def nine_ok(n, low):
    gap = cancel(together((1 + 2 * s / n) * low - right_side(n) * U[n]))
    num, den = fraction(gap)
    if Poly(den, s).eval(BALL[n]["top"]) < 0:
        num, den = -num, -den
    quotient, rest = divmod(Poly(num, s, domain="QQ"), Poly(s, s, domain="QQ"))
    top = BALL[n]["top"]
    return rest.is_zero and positive(den, s, 0, top) and positive(quotient.as_expr(), s, 0, top)


for n in BALL:
    report(nine_ok(n, BALL[n]["L"]), "n=%d s_n=%s" % (n, BALL[n]["top"]))


def eight_ok(n, order, low):
    """Inequality (8) at one rational order, in dimension N = n + 2."""
    d, h = BALL[n], n // 2 + 1
    c = [x.subs(s, order) if hasattr(x, "subs") else x for x in d["c"]]
    taylor = sum(rf(-order, j) / factorial(j) * t**j for j in range(d["J"] + 1))
    basis = [P(k, h, order) for k in range(len(c))]
    trial = sum(x * b for x, b in zip(c, basis)).expand()
    image = sum(x * m(k, h, order) * b for k, (x, b) in enumerate(zip(c, basis)))
    return (positive(trial, t, 0, 1)
            and positive((image - low * taylor * trial).expand(), t, 0, 1))


print("part 3: inequality (8) on 0 <= t <= 1, and the resulting ball ratios")
for n in BALL:
    for order in BALL[n]["orders"]:
        low = BALL[n]["L"].subs(s, order)
        ratio = (1 + 2 * order / n) * low / U[n].subs(s, order)
        rhs = right_side(n).subs(s, order)
        report(eight_ok(n, order, low) and ratio > rhs,
               "n=%d s=%s  lambda2/lambda1 >= %s > %s" % (n, order, six(ratio, False), rhs))

# ---------------------------------------------------------------- part 4
print("part 4: altered inputs are rejected")
for row in ROWS:
    order, n, beta, e0, p = row
    report(not row_ok((order, n, beta, e0 * Q(11, 10), p)),
           "s=%s n=%d with E0 raised by a tenth" % (order, n))
for n in BALL:
    top = BALL[n]["top"]
    report(not eight_ok(n, top, BALL[n]["L"].subs(s, top) * Q(11, 10)),
           "n=%d s=%s inequality (8) with L raised by a tenth" % (n, top))
    report(not nine_ok(n, BALL[n]["L"] - s), "n=%d inequality (9) with L lowered by s" % n)

print("ALL EXACT CHECKS PASS" if not failures else "%d CHECKS FAILED" % failures)
sys.exit(1 if failures else 0)
