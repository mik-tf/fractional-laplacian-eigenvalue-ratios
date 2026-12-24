/* eig_ratio_certifier.c : integer interval certificates, no floating point at all.
 *
 * PART A. Refutes, on unit balls, the k=1 consequence of Theorem 1.1, eq. (1.16),
 *   of L. Zeng, arXiv:2109.11202v2,
 *     lambda2/lambda1 <= 1 + 4s(n+2s-2)/n^2         (restricted (-Delta)^s, s<1)
 *   for n=2, all 0<s<=3/5 and n=4, all 0<s<=1/3.  (n=1, s=1/m, m>=3 is not
 *   treated: there n+2s-2 < 0 and (1.16) has a negative number under the root.)
 *   Units: lambda1(B^n) <= mu0(n) U(s),  first l=1 eigenvalue >= mu0(n+2) L(s),
 *   mu0(n+2)/mu0(n) = 1+2s/n.  L: Barta with (1-t)^s sum c_k(s) P_k(t), t=|x|^2,
 *   using (1-t)^s <= Taylor truncation T_N.  U: Rayleigh quotient of
 *   (1-t)^s (1 + a(s) P_1).  Both sides agree at s=0, so slopes (f(s)-f(0))/s
 *   are enclosed and shown positive.
 * PART B. Corrected bound lambda2/lambda1 <= 1 + s(2s+n-2)/(beta E(beta)) at
 *   s=3, n=2,3,4: Barta certificate E(beta) >= E for -Delta + r^6 - beta r^4.
 * PART D. The same certificate for s=4 and s=5/2, n=2,3,4: -Delta + r^(2s) -
 *   beta r^(2s-2), trial p(r) exp(-q(r)) with integer polynomials p, q.
 * PART C. Mutations of A, B and D which must be rejected: 5 for A and B, 6 for D.
 *
 * min_slope is a certified lower bound taken from interval cells, rounded down;
 * it is not the true minimum.  W is __int128: at -O2 the compiler may move its two
 * 64-bit halves through xmm registers (integer moves only), and __divti3/__modti3
 * are the libgcc 128-bit integer division routines.
 *
 * Build: gcc -std=gnu99 -O2 -ffp-contract=off -mno-fma eig_ratio_certifier.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef __int128 W;
#define Q 48
#define ONE ((W)1 << Q)
#define LIM ((W)1 << 126)
typedef struct { W a, b; } I;            /* closed interval, scaled by 2^Q   */
typedef struct { I z, v, d; } S;         /* f(0), f(cell), (f(s)-f(0))/s     */
static uint64_t H = 1469598103934665603ULL;
static void mix(W x) { for (int i = 0; i < 16; i++) { H ^= (uint64_t)(x >> (8*i)) & 255; H *= 1099511628211ULL; } }
static void die(const char *m) { printf("ABORT %s\n", m); exit(2); }
static W fl(W x, W y) { W q = x / y; return (x % y != 0 && ((x < 0) != (y < 0))) ? q - 1 : q; }
static W ce(W x, W y) { return -fl(-x, y); }
static W mulx(W x, W y) { W r; if (__builtin_mul_overflow(x, y, &r) || r > LIM || r < -LIM) die("overflow"); return r; }
static W addx(W x, W y) { W r; if (__builtin_add_overflow(x, y, &r) || r > LIM || r < -LIM) die("overflow"); return r; }
static I rat(int64_t p, int64_t q) { W m = mulx(p, ONE); I r = { fl(m, q), ce(m, q) }; return r; }
static I add(I x, I y) { I r = { addx(x.a, y.a), addx(x.b, y.b) }; return r; }
static I neg(I x) { I r = { -x.b, -x.a }; return r; }
static I sub(I x, I y) { return add(x, neg(y)); }
static I mul(I x, I y) {
  W p[4] = { mulx(x.a,y.a), mulx(x.a,y.b), mulx(x.b,y.a), mulx(x.b,y.b) }, l = p[0], h = p[0];
  for (int i = 1; i < 4; i++) { if (p[i] < l) l = p[i]; if (p[i] > h) h = p[i]; }
  I r = { fl(l, ONE), ce(h, ONE) }; return r;
}
static I dvd(I x, I y) {                 /* y > 0 */
  if (y.a <= 0) die("division");
  W n1 = mulx(x.a, ONE), n2 = mulx(x.b, ONE);
  I r = { fl(n1, n1 >= 0 ? y.b : y.a), ce(n2, n2 >= 0 ? y.a : y.b) }; return r;
}
static S con(int64_t p, int64_t q) { S r; r.z = r.v = rat(p, q); r.d = rat(0, 1); return r; }
static S var(I s) { S r; r.z = rat(0, 1); r.v = s; r.d = rat(1, 1); return r; }
static S sadd(S x, S y) { S r = { add(x.z,y.z), add(x.v,y.v), add(x.d,y.d) }; return r; }
static S ssub(S x, S y) { S r = { sub(x.z,y.z), sub(x.v,y.v), sub(x.d,y.d) }; return r; }
static S smul(S x, S y) { S r = { mul(x.z,y.z), mul(x.v,y.v), add(mul(x.d,y.z), mul(x.v,y.d)) }; return r; }
static S sdiv(S x, S y) {
  S r; r.z = dvd(x.z, y.z); r.v = dvd(x.v, y.v);
  r.d = dvd(sub(x.d, mul(r.z, y.d)), y.v); return r;
}
/* p/q + (u/w) s */
static S lin(S s, int64_t p, int64_t q, int64_t u, int64_t w) { return sadd(con(p,q), smul(con(u,w), s)); }

/* ---------- PART A data: all coefficients are integers over 1000 ---------- */
typedef struct { int n, K, D, N, sp, sq; int64_t l[3], a[3], c[3][4]; } FR;
static const FR F2 = { 2, 2, 2, 6, 3, 5, {320,810,0}, {-570,910,-600},
  {{-850,1660,-1240,0},{140,-500,490,0},{0,0,0,0}} };
static const FR F4 = { 4, 3, 3, 16, 1, 3, {1126,202,24}, {-700,1060,-830},
  {{-760,456,2610,-5000},{71,158,-1676,2706},{1,-96,524,-783}} };
static S poly(S s, const int64_t *c, int d) {
  S r = con(c[d], 1000); while (d-- > 0) r = sadd(smul(r, s), con(c[d], 1000)); return r;
}
static S mu(int k, S s, int h) {
  S r = con(1, 1);
  for (int i = 0; i < k; i++) r = smul(r, smul(lin(s,1,1,1,i+1), lin(s,1,1,1,h+i)));
  return r;
}
static I ipoly_P(int k, I s, int h, I y) { /* k! P_k^{(s,h-1)}(2t-1), y=1-t */
  I r = rat(0,1), yj = rat(1,1); int64_t C = 1;
  for (int j = 0; j <= k; j++) {
    I u = mul(rat((j & 1) ? -C : C, 1), yj);
    for (int i = 0; i < j; i++) u = mul(u, add(s, rat(k + h + i, 1)));
    for (int i = 0; i < k - j; i++) u = mul(u, add(s, rat(j + 1 + i, 1)));
    r = add(r, u); yj = mul(yj, y); C = C * (k - j) / (j + 1);
  }
  return r;
}
static W best; static long cells;
/* Barta: slope of sum c_k P_k (mu_k - L T_N) > 0 and sum c_k P_k > 0 */
static int barta(const FR *f, I s, I t, int64_t bump, int dep) {
  int h = f->n / 2 + 1; S sv = var(s); I y = sub(rat(1,1), t);
  I tau = rat(0,1), pr = rat(1,1), tj = t;      /* T_N = 1 - s tau */
  for (int j = 1; j <= f->N; j++) {
    tau = add(tau, mul(mul(tj, pr), rat(1, j)));
    pr = mul(pr, sub(rat(1,1), mul(s, rat(1, j)))); tj = mul(tj, t);
  }
  int64_t l[3] = { f->l[0] + bump, f->l[1], f->l[2] };
  S L = sadd(con(1,1), smul(sv, poly(sv, l, 2)));
  S T; T.z = rat(1,1); T.d = neg(tau); T.v = sub(rat(1,1), mul(s, tau));
  S LT = smul(L, T); I g = rat(0,1), pos = rat(0,1);
  for (int k = 0; k <= f->K; k++) {
    I ck = k ? poly(sv, f->c[k-1], f->D).v : rat(1,1);
    I cp = mul(ck, ipoly_P(k, s, h, y));
    pos = add(pos, cp); g = add(g, mul(cp, ssub(mu(k, sv, h), LT).d));
  }
  if (g.a > 0 && pos.a > 0) { cells++; if (g.a < best) best = g.a; mix(g.a); mix(pos.a); return 1; }
  if (g.b <= 0 || pos.b <= 0 || dep == 0) return 0;
  if (mulx(4, addx(s.b, -s.a)) > addx(t.b, -t.a)) {
    W m = addx(s.a, s.b) / 2; I p = { s.a, m }, q = { m, s.b };
    return barta(f, p, t, bump, dep-1) && barta(f, q, t, bump, dep-1);
  } else {
    W m = addx(t.a, t.b) / 2; I p = { t.a, m }, q = { m, t.b };
    return barta(f, s, p, bump, dep-1) && barta(f, s, q, bump, dep-1);
  }
}
/* U = num/den, exact rational functions of s for even n */
static void upper(const FR *f, S s, S *num, S *den) {
  int h = f->n / 2; S A = poly(s, f->a, 2), two = con(2,1);
  S c0 = lin(s,1,1,1,1), c1 = lin(s,-(h+1),1,-1,1);
  S q1 = sdiv(lin(s,1,1,1,1), lin(s,1+h,1,1,1));
  S q2 = smul(q1, sdiv(lin(s,2,1,1,1), lin(s,2+h,1,1,1)));
  S r1 = sdiv(lin(s,1,1,2,1), lin(s,1+h,1,2,1));
  S r2 = smul(r1, sdiv(lin(s,2,1,2,1), lin(s,2+h,1,2,1)));
  S R = con(1,1);
  for (int i = 1; i <= h; i++) R = smul(R, sdiv(lin(s,i,1,1,1), lin(s,i,1,2,1)));
  S nP = sadd(smul(c0,c0), sadd(smul(two, smul(smul(c0,c1),q1)), smul(smul(c1,c1),q2)));
  *num = sadd(con(1,1), smul(smul(smul(A,A), mu(1,s,h)), nP));
  S d0 = sadd(con(1,1), smul(A,c0)), d1 = smul(A,c1);
  *den = smul(R, sadd(smul(d0,d0), sadd(smul(two, smul(smul(d0,d1),r1)), smul(smul(d1,d1),r2))));
}
static S Lratio(const FR *f, S s) {
  return smul(lin(s,1,1,2,f->n), sadd(con(1,1), smul(s, poly(s, f->l, 2))));
}
static S claim(const FR *f, S s) {   /* 1 + 4s(n+2s-2)/n^2 */
  int n = f->n; return sadd(con(1,1), smul(s, lin(s, 4*(n-2), n*n, 8, n*n)));
}
static int refute(const FR *f, I s, int dep) {
  S v = var(s), nu, de; upper(f, v, &nu, &de);
  S G = ssub(smul(Lratio(f, v), de), smul(claim(f, v), nu));
  if (G.d.a > 0 && de.v.a > 0) { cells++; if (G.d.a < best) best = G.d.a; mix(G.d.a); return 1; }
  if (G.d.b <= 0 || dep == 0) return 0;
  W m = addx(s.a, s.b) / 2; I p = { s.a, m }, q = { m, s.b };
  return refute(f, p, dep-1) && refute(f, q, dep-1);
}
static void dec(W x, int up) {         /* 6 decimals, directed rounding */
  W y = up ? ce(mulx(x, 1000000), ONE) : fl(mulx(x, 1000000), ONE);
  if (y < 0) { putchar('-'); y = -y; }
  printf("%lld.%06lld", (long long)(y / 1000000), (long long)(y % 1000000));
}
static void sci(W x) {                 /* d.dddddde-XX, rounded down, x >= 0; integers only */
  W nu = mulx(x, 1000000), de = ONE; int e = 0;
  if (x <= 0) { printf("0.000000e+00"); return; }
  while (nu >= mulx(10000000, de)) { de = mulx(de, 10); e++; }
  while (nu < mulx(1000000, de)) { nu = mulx(nu, 10); e--; }
  W m = nu / de;
  printf("%lld.%06llde%c%02d", (long long)(m / 1000000), (long long)(m % 1000000), e < 0 ? '-' : '+', e < 0 ? -e : e);
}
static int partA(const FR *f) {
  I s = { 0, rat(f->sp, f->sq).b }, t = { 0, ONE };
  best = LIM; cells = 0; int a = barta(f, s, t, 0, 40);
  printf("A n=%d 0<s<=%d/%d  Barta lower bound     %s cells=%ld min_slope>=", f->n, f->sp, f->sq, a ? "PROVED" : "FAIL", cells); sci(a ? best : 0);
  best = LIM; cells = 0; int b = refute(f, s, 40);
  printf("\nA n=%d 0<s<=%d/%d  claim violated on ball %s cells=%ld min_slope>=", f->n, f->sp, f->sq, b ? "PROVED" : "FAIL", cells); sci(b ? best : 0);
  putchar('\n');
  static const int tab[][2] = { {3,5},{1,2},{1,3},{1,4},{1,5},{1,10},{1,100} };
  for (int i = 0; i < 7; i++) if (tab[i][0] * f->sq <= f->sp * tab[i][1]) {
    S v = var(rat(tab[i][0], tab[i][1])), nu, de; upper(f, v, &nu, &de);
    I r = dvd(mul(Lratio(f, v).v, de.v), nu.v);
    printf("    s=%d/%-3d lambda2/lambda1 >= ", tab[i][0], tab[i][1]); dec(r.a, 0);
    printf("   published upper bound <= "); dec(claim(f, v).v.b, 1); putchar('\n'); mix(r.a);
  }
  return a && b;
}

/* ---------- PART B: s=3 ---------- */
typedef struct { int n, b10, e100; int64_t p[7]; } CB;  /* p over 10^5 */
static const CB B[3] = {
  { 2, 16, 149, {100000,-77346,48228,-22165,6821,-1215,94} },
  { 3, 18, 238, {100000,-84756,53182,-23688,6899,-1149,83} },
  { 4, 19, 350, {100000,-91384,57977,-25487,7247,-1175,82} } };
static int posA(const W *g, int d, W sc, I t, int dep) {
  I r = rat(0,1);
  for (int j = d; j >= 0; j--) { I c = { fl(mulx(g[j], ONE), sc), ce(mulx(g[j], ONE), sc) }; r = add(mul(r, t), c); }
  if (r.a > 0) { cells++; if (r.a < best) best = r.a; mix(r.a); return 1; }
  if (r.b <= 0 || dep == 0) return 0;
  W m = addx(t.a, t.b) / 2; I p = { t.a, m }, q = { m, t.b };
  return posA(g, d, sc, p, dep-1) && posA(g, d, sc, q, dep-1);
}
static int positive(const W *g, int d, W sc, int R) {   /* on [0,R], then shifted coefficients */
  I t = { 0, mulx(R, ONE) }; if (!posA(g, d, sc, t, 40)) return 0;
  W c[24]; for (int j = 0; j <= d; j++) c[j] = g[j];
  for (int i = 0; i < d; i++) for (int j = d - 1; j >= i; j--) c[j] = addx(c[j], mulx(R, c[j+1]));
  for (int j = 0; j <= d; j++) if (c[j] <= 0) return 0;
  return 1;
}
static int cert(const CB *q, int e100) {
  /* psi = p(t) exp(-t^2/4 + beta t/4), t=r^2, al=-beta/2=-b/20.  (H psi - E psi)/exp =
     sum p_j { ((n+2-al^2)t + n al - E) t^j + 4(t^2+al t) j t^(j-1)
               - 2 n j t^(j-1) - 4 j(j-1) t^(j-1) }, multiplied here by 400. */
  W g[8] = {0}, p[7]; int n = q->n, b = q->b10;
  for (int j = 0; j < 7; j++) {
    W c = p[j] = q->p[j];
    g[j+1] = addx(g[j+1], mulx(c, 400*(n+2) - b*b + 1600*j));
    g[j]   = addx(g[j], mulx(c, -20*n*b - 4*e100 - 80*b*j));
    if (j) g[j-1] = addx(g[j-1], mulx(c, -(800*n*j + 1600*j*(j-1))));
  }
  return positive(p, 6, 100000, 8) && positive(g, 7, 40000000, 8);
}
static int partB(const CB *q) {
  best = LIM; cells = 0; int ok = cert(q, q->e100), n = q->n;
  I r = add(rat(1,1), rat(3000 * (n + 4), (int64_t)q->b10 * q->e100));
  printf("B s=3 n=%d beta=%d/10 E(beta)>=%d/100 %s cells=%ld  lambda2/lambda1 <= ", n, q->b10, q->e100, ok ? "PROVED" : "FAIL", cells);
  dec(r.b, 1); printf("   classical "); dec(rat(n*n + 12*(n+4), n*n).b, 1); putchar('\n'); mix(r.b);
  return ok;
}

/* ---------- PART D: s=4 and s=5/2, m=2s ---------- */
typedef struct { int m, n, b10, e100, dp, q[4]; int64_t p[13]; } CD;  /* q' over 10, p over 10^6 */
static const CD D[6] = {
  { 8, 2, 17, 170, 12, {0,5,0,10}, {1000000,0,-178065,0,230235,0,-66687,0,21878,0,-11377,0,1789} },
  { 8, 3, 18, 283, 12, {0,5,0,10}, {1000000,0,-225616,0,242358,0,-78112,0,25470,0,-11222,0,1690} },
  { 8, 4, 18, 434, 12, {0,5,0,10}, {1000000,0,-294311,0,250336,0,-85336,0,23248,0,-8797,0,1326} },
  { 5, 2, 16, 135,  7, {0,0,10,0}, {1000000,0,-360180,432687,-174715,31774,-26002,8317} },
  { 5, 3, 18, 222,  7, {0,0,10,0}, {1000000,0,-401109,461914,-200378,45857,-27635,7833} },
  { 5, 4, 19, 332,  7, {0,0,10,0}, {1000000,0,-444538,456041,-169393,15602,-12386,5152} } };
static int certD(const CD *q, int e100) {
  /* psi = p exp(-q).  100 (H psi - E psi) exp(q) = -100 p'' + 200 q'p' + 100(q''-q'^2)p
     - 100(n-1)(p'-q'p)/r + 100(r^m - beta r^(m-2) - E)p.  p'(0)=q'(0)=0. */
  W g[24] = {0}, p[24] = {0}; int n = q->n, m = q->m, dg = q->dp + m;
  if (q->p[1] || q->q[0]) die("not smooth at 0");
  for (int k = 0; k <= q->dp; k++) {
    W c = p[k] = q->p[k];
    if (k > 1) g[k-2] = addx(g[k-2], mulx(c, -100 * k * (k + n - 2)));
    for (int i = 1; i < 4; i++) {
      g[k+i-1] = addx(g[k+i-1], mulx(c, 10 * q->q[i] * (2*k + i + n - 1)));
      for (int j = 1; j < 4; j++) g[k+i+j] = addx(g[k+i+j], mulx(c, -q->q[i] * q->q[j]));
    }
    g[k+m] = addx(g[k+m], mulx(c, 100)); g[k+m-2] = addx(g[k+m-2], mulx(c, -10 * q->b10)); g[k] = addx(g[k], mulx(c, -e100));
  }
  if (m % 2) return positive(p, q->dp, 1000000, 4) && positive(g, dg, 100000000, 4);
  for (int k = 0; k <= dg; k++) {        /* even case: rewrite in t = r^2 */
    if (k % 2) { if (g[k] || p[k]) die("odd term"); }
    else { g[k/2] = g[k]; p[k/2] = p[k]; }
  }
  return positive(p, q->dp / 2, 1000000, 8) && positive(g, dg / 2, 100000000, 8);
}
static int partD(const CD *q) {
  best = LIM; cells = 0; int ok = certD(q, q->e100), n = q->n, m = q->m;
  I r = add(rat(1,1), rat(500 * m * (m + n - 2), (int64_t)q->b10 * q->e100));
  printf("D s=%d/2 n=%d beta=%d/10 E(beta)>=%d/100 %s cells=%ld  lambda2/lambda1 <= ", m, n, q->b10, q->e100, ok ? "PROVED" : "FAIL", cells);
  dec(r.b, 1); printf("   classical form "); dec(rat(n*n + 2*m*(m+n-2), n*n).b, 1); putchar('\n'); mix(r.b);
  return ok;
}
int main(void) {
  int ok = partA(&F2) & partA(&F4);
  for (int i = 0; i < 3; i++) ok &= partB(&B[i]);
  printf("digest of parts A and B %016llx\n", (unsigned long long)H);
  for (int i = 0; i < 6; i++) ok &= partD(&D[i]);
  uint64_t keep = H; int bad = 0, badD = 0;
  const FR *f[2] = { &F2, &F4 };
  for (int i = 0; i < 2; i++) { I s = { 0, rat(f[i]->sp, f[i]->sq).b }, t = { 0, ONE }; bad += barta(f[i], s, t, 200, 40); }
  for (int i = 0; i < 3; i++) bad += cert(&B[i], B[i].e100 + 15);
  for (int i = 0; i < 6; i++) badD += certD(&D[i], D[i].e100 + 15);
  H = keep;
  printf("C mutated certificates accepted: A and B %d of 5, D %d of 6 (must be 0)\n", bad, badD);
  bad += badD;
  printf("digest %016llx  %s\n", (unsigned long long)H, ok && !bad ? "ALL CERTIFIED" : "NOT CERTIFIED");
  return !(ok && !bad);
}
