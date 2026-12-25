---
title: "Universal Bounds for the Ratio of the First Two Eigenvalues of Restricted Fractional Laplacians"
description: "A published universal inequality for the eigenvalues of the restricted fractional Laplacian fails on the interval in dimension one and on the unit ball in dimensions two and four. A corrected universal bound on the ratio of the first two eigenvalues holds for every real order s with 2s + n > 2."
author: "Michaël Perreault"
date: "2026-12-25"
format: "article"
mainfont: "Latin Modern Roman"
mainfontoptions: "SmallCapsFont=Latin Modern Roman Caps"
sansfont: "Latin Modern Sans"
monofont: "Latin Modern Mono"
greekfont: "cmunrm.otf"
greekfontoptions: "BoldFont=cmunbx.otf,ItalicFont=cmunti.otf,BoldItalicFont=cmunbi.otf"
toc: false
header_footer_policy: "all"
footer: "© 2026 Michaël Perreault · CC BY 4.0"
pageof: true
date_footer: "YYYY-MM-DD"
header_title: "Eigenvalue ratios for fractional Laplacians"
header-includes:
  - \usepackage{float}
  - \usepackage{needspace}
  - \floatplacement{figure}{H}
  - \newtheorem{proposition}{Proposition}
  - \AtBeginDocument{\everymath{}}
---

Michaël Perreault, ORCID 0009-0003-0017-7658, Independent researcher.

**Abstract.** Let $0<\lambda_1\le\lambda_2\le\cdots$ be the eigenvalues of the restricted fractional Laplacian $(-\Delta)^s$ on a bounded open set $\Omega\subset\mathbb{R}^n$. A universal inequality published by Zeng implies $\lambda_2/\lambda_1\le1+4s(n+2s-2)/n^2$ for a range of orders that includes $s=1/m$ with $m\ge2$. We show that this inequality fails for $n=1$ at $s=1/2$ on every $\Omega$, and that on the unit ball it fails for $n=2$, $0<s\le3/5$ and for $n=4$, $0<s\le1/3$; the ball results are proved with certified integer interval arithmetic. We then prove a universal bound that holds for every real $s>0$ with $2s+n>2$. It reads $\lambda_2/\lambda_1\le1+s(2s+n-2)/(\beta E(\beta))$, where $E(\beta)$ is the lowest eigenvalue of the Schrödinger operator $-\Delta+|x|^{2s}-\beta|x|^{2s-2}$ on $\mathbb{R}^n$ and $\beta>0$ is any number with $E(\beta)>0$. For $s=5/2,3,4$ and $n=2,3,4$ we give nine certified rational values. For every real $s\ge1$ we show that the simpler bound $1+4s(n+2s-2)/n^2$ is correct, and that the new bound, optimized over $\beta$, is never weaker.

**Keywords.** Fractional Laplacian, universal eigenvalue inequality, eigenvalue ratio, poly-Laplacian, Schrödinger operator, interval arithmetic.

*Version 1.0.1, 2026-12-25. DOI: [10.5281/zenodo.25619367](https://doi.org/10.5281/zenodo.25619367). CC BY 4.0; the accompanying code is MIT-licensed.*

# Introduction {#sec.intro}

Let $\Omega$ be a nonempty bounded open set in $\mathbb{R}^n$ and let $s>0$ be real. Write $\hat u$ for the unitary Fourier transform of $u$, and set
$$
a(u,v)=\int_{\mathbb{R}^n}|\xi|^{2s}\,\hat u(\xi)\,\overline{\hat v(\xi)}\,d\xi .
$$
Let $X$ be the closure of $C_c^\infty(\Omega)$ in the Sobolev space $H^s(\mathbb{R}^n)$. The space $X$ embeds compactly in $L^2(\Omega)$, so the form $a$ on $X$ defines a positive self-adjoint operator with discrete spectrum
$$
0<\lambda_1\le\lambda_2\le\lambda_3\le\cdots .
$$
This operator is the *restricted fractional Laplacian* of order $s$ on $\Omega$. For $s=1$ it is the Dirichlet Laplacian, and for integer $s\ge2$ it is the poly-Laplacian $(-\Delta)^s$ with Dirichlet conditions. It differs from the power $s$ of the Dirichlet Laplacian of $\Omega$, which is a different operator unless $s=1$.

A bound on eigenvalues is called *universal* when its constants depend on $n$ and $s$ but not on $\Omega$. The first one is due to Payne, Pólya and Weinberger [PPW56], who proved $\lambda_2/\lambda_1\le3$ for the Laplacian in the plane; their argument gives $1+4/n$ in dimension $n$. Ashbaugh and Benguria [AB92] later found the sharp constant for $s=1$, attained by the ball. For the poly-Laplacian, Jost, Li-Jost, Wang and Xia [JLWX11] survey and extend the known universal bounds. Taken for the first two eigenvalues, their inequality (1.10) reads
$$
\frac{\lambda_2}{\lambda_1}\le 1+\frac{4s(n+2s-2)}{n^2} \tag{1}
$$
for integer $s$.

For order $s=1/2$ and $n\ge2$, Harrell and Yildirim Yolcu [HY09] proved a universal bound for the operator studied here, the generator of the Cauchy process on $\Omega$. The case of mass zero in their Theorem 2.1, inequality (2.7), is
$$
\frac{\lambda_2}{\lambda_1}\le\frac{n+1}{n-1}.
$$

For more general fractional orders, Zeng [Zen22] states the following in Theorem 1.1, inequality (1.16) of the arXiv version 2:
$$
\sum_{i=1}^{n}(\lambda_{i+1}-\lambda_1)^{1/2}\le\bigl[4s(n+2s-2)\lambda_1\bigr]^{1/2}. \tag{2}
$$
The hypotheses there are that $s=1/m$ with an integer $m\ge2$, or that $s>1/2$ is rational, with no restriction on $n$. Since each of $\lambda_2,\ldots,\lambda_{n+1}$ is at least $\lambda_2$, inequality (2) implies $n(\lambda_2-\lambda_1)^{1/2}\le[4s(n+2s-2)\lambda_1]^{1/2}$, which is (1). So a set $\Omega$ that violates (1) also violates (2).

Our first two results show that (2) is not correct as stated.

```{=latex}
\begin{theorem}[Dimension one]\label{thm.one}
Let $n=1$ and let $\Omega\subset\mathbb{R}$ be any nonempty bounded open set.
\begin{enumerate}
\item[(a)] If $s=1/2$, then $\lambda_2>\lambda_1$, while (2) asserts $\lambda_2=\lambda_1$. So (2) is false for every $\Omega$.
\item[(b)] If $s=1/m$ with an integer $m\ge3$, the number under the square root on the right of (2) is negative, so (2) has no meaning as a real inequality, and (1) is false for every $\Omega$.
\end{enumerate}
\end{theorem}
```

<!-- statement
id: thm.one
label: PROVED
-->

The second result concerns the unit ball. Both (1) and (2) are invariant under scaling, so it applies to balls of every radius.

```{=latex}
\begin{theorem}[The ball]\label{thm.ball}
Let $\Omega$ be the unit ball of $\mathbb{R}^n$. Inequalities (1) and (2) are both false in each of these cases:
\begin{enumerate}
\item[(a)] $n=2$ and $0<s\le 3/5$;
\item[(b)] $n=4$ and $0<s\le 1/3$.
\end{enumerate}
\end{theorem}
```

<!-- statement
id: thm.ball
label: PROVED
certificate: code/expected_output.txt
-->

For $n=2$ this covers every order $s=1/m$ with $m\ge2$ and every rational $s$ in $(1/2,3/5]$. For $n=4$ it covers every $s=1/m$ with $m\ge3$. Figure \ref{fig.ball} compares a proved lower bound for the ratio on the ball with the right side of (1).

![Theorem \ref{thm.ball}. The solid curve is the lower bound for $\lambda_2/\lambda_1$ on the unit ball that the proof establishes, and the dashed curve is the right side of (1). Left: $n=2$, $0<s\le3/5$. Right: $n=4$, $0<s\le1/3$. Inequality (1) would require the ratio to lie on or below the dashed curve.](figures/ball_ratio.pdf){#fig.ball width=92%}

<!-- audio-description
Two graphs side by side, both with the order s on the horizontal axis and the eigenvalue ratio on the vertical axis. The left graph is for the disk in dimension two, with s from 0 to 3/5. The right graph is for the ball in dimension four, with s from 0 to 1/3. In each graph a solid curve, the proved lower bound for the ratio, lies above a dashed curve, the value that inequality (1) allows. Both curves start at 1 when s is 0.
-->

The next result is a universal bound that holds for all orders for which its terms are defined. For $\beta>0$ let $E(\beta)$ be the bottom of the spectrum of the Schrödinger operator
$$
-\Delta+|x|^{2s}-\beta|x|^{2s-2}\qquad\text{on }L^2(\mathbb{R}^n). \tag{3}
$$
It depends on $n$, $s$ and $\beta$ only.

```{=latex}
\begin{theorem}[Universal bound]\label{thm.main}
Let $n\ge1$ and let $s>0$ be real with $2s+n-2>0$. Then $E(\beta)$ is finite for every $\beta>0$ and positive for all small $\beta>0$. For every nonempty bounded open $\Omega\subset\mathbb{R}^n$ and every $\beta>0$ with $E(\beta)>0$,
\[
\frac{\lambda_2}{\lambda_1}\le1+\frac{s(2s+n-2)}{\beta E(\beta)} .
\]
\end{theorem}
```

<!-- statement
id: thm.main
label: PROVED
-->

The condition $2s+n-2>0$ excludes only $n=1$ with $s\le1/2$. For $s=1$ the operator (3) is a shifted harmonic oscillator, $E(\beta)=n-\beta$, and the choice $\beta=n/2$ gives $1+4/n$, the bound of Payne, Pólya and Weinberger.

```{=latex}
\begin{theorem}[Certified values]\label{thm.values}
For the nine pairs $(s,n)$ with $s\in\{5/2,3,4\}$ and $n\in\{2,3,4\}$, the ratio $\lambda_2/\lambda_1$ is at most the rational number in the column ``bound'' of Table 1, for every nonempty bounded open $\Omega\subset\mathbb{R}^n$.
\end{theorem}
```

<!-- statement
id: thm.values
label: PROVED
certificate: code/expected_output.txt
-->

Each row of Table 1 gives the pair $(s,n)$, the value of $\beta$ used, the certified lower bound for $E(\beta)$, the resulting bound for $\lambda_2/\lambda_1$ and its decimal value rounded upward, and, for comparison, the right side of (1).

| $s$ | $n$ | $\beta$ | $E(\beta)\ge$ | bound | decimal, rounded up | right side of (1) |
|:--|:--|:--|:--|:--|:--|:--|
| $5/2$ | 2 | 1.6 | 1.35 | $733/108$ | 6.787038 | 13.5 |
| $5/2$ | 3 | 1.8 | 2.22 | $1583/333$ | 4.753754 | 7.666667 |
| $5/2$ | 4 | 1.9 | 3.32 | $5952/1577$ | 3.774255 | 5.375 |
| $3$ | 2 | 1.6 | 1.49 | $1274/149$ | 8.550336 | 19 |
| $3$ | 3 | 1.8 | 2.38 | $301/51$ | 5.901961 | 10.333334 |
| $3$ | 4 | 1.9 | 3.50 | $613/133$ | 4.609023 | 7 |
| $4$ | 2 | 1.7 | 1.70 | $3489/289$ | 12.072665 | 33 |
| $4$ | 3 | 1.8 | 2.83 | $2283/283$ | 8.067138 | 17 |
| $4$ | 4 | 1.8 | 4.34 | $11953/1953$ | 6.120328 | 11 |

: Universal upper bounds for $\lambda_2/\lambda_1$ from Theorem \ref{thm.main}, with the certified lower bound for $E(\beta)$ used in each case.

The last result says that for $s\ge1$ the simpler constant in (1) is correct, for every real order.

```{=latex}
\begin{proposition}[Orders at least one]\label{prop.c}
Let $s\ge1$ be real and $n\ge1$. Then (1) holds for every nonempty bounded open $\Omega\subset\mathbb{R}^n$. Moreover
\[
\sup_{\beta>0}\beta E(\beta)\ge\frac{n^2}{4},
\]
so the bound of Theorem \ref{thm.main}, optimized over $\beta$, is never weaker than (1).
\end{proposition}
```

<!-- statement
id: prop.c
label: PROVED
-->

**Scope and relation to earlier work.** At $s=1/2$ a universal bound was known before for every $n\ge2$, the one of [HY09] above; Theorem \ref{thm.main} gives a strictly smaller number there, as the remark at the end of Section \ref{sec.main} shows. Theorems \ref{thm.one} and \ref{thm.ball} concern the statement of Theorem 1.1 in [Zen22], in the arXiv version 2. That paper quotes a related inequality from Chen and Zeng [CZ17]. No statement is made here about that inequality. For integer $s$, inequality (1) is classical, and Proposition \ref{prop.c} adds only the non-integer orders by a uniform argument. We make no statement about the full inequality (2) for $s\ge1$. For the values in Table 1 we make no claim of priority or optimality. At $s=2$ we give no certified value and claim no improvement: for the clamped plate, Tanaka [Tan26] states the bound $1+64(n+2)/(8n^2+12n-1)$, which is $311/55<5.655$ for $n=2$, and smaller constants obtained by a further test.

Section \ref{sec.main} proves Theorem \ref{thm.main}, Section \ref{sec.propc} proves Proposition \ref{prop.c}, and Section \ref{sec.values} proves Theorem \ref{thm.values}. Section \ref{sec.counter} proves Theorems \ref{thm.one} and \ref{thm.ball}, and Section \ref{sec.gap} locates the step in [Zen22] that fails. Section \ref{sec.cert} describes the computer-assisted part.

# Proof of the universal bound {#sec.main}

Throughout this section $2s+n-2>0$.

**Multiplication by coordinates.** If $\chi\in C_c^\infty(\mathbb{R}^n)$, multiplication by $\chi$ is bounded on $H^s(\mathbb{R}^n)$ and maps $C_c^\infty(\Omega)$ to itself. Given a polynomial $p$, choose $\chi=1$ near $\overline\Omega$. Then $pu=(\chi p)u$ lies in $X$ for every $u\in X$. In particular $x_iu$ and $|x|^2u$ lie in $X$.

The first lemma is the commutator identity behind the bound. The function $\hat u$ is smooth because $u$ has compact support.

```{=latex}
\begin{lemma}[Commutator identity]\label{lem.comm}
Let $u\in X$ and $K=\int|\xi|^{2s-2}|\hat u|^2\,d\xi$. Then $K$ is finite and
\[
\sum_{i=1}^n a(x_iu,x_iu)=\mathrm{Re}\,a(u,|x|^2u)+s(2s+n-2)K .
\]
\end{lemma}
```

<!-- statement
id: lem.comm
label: PROVED
-->

*Proof of Lemma \ref{lem.comm}.* Write $g=\hat u$ and $w=|\xi|^{2s}$. Near the origin $g$ is bounded and $2s-2+n>0$; at infinity $|\xi|^{2s-2}\le1+|\xi|^{2s}$ for $|\xi|\ge1$. So $K$ is finite. The transforms of $x_iu$ and $|x|^2u$ are $i\,\partial_ig$ and $-\Delta g$. Hence $\sum_ia(x_iu,x_iu)=\int w|\nabla g|^2$ and $\mathrm{Re}\,a(u,|x|^2u)=-\mathrm{Re}\int w\,g\,\overline{\Delta g}$, and both integrals converge absolutely because $u$, $x_iu$ and $|x|^2u$ lie in $X$. From $\Delta|g|^2=2|\nabla g|^2+2\,\mathrm{Re}(g\,\overline{\Delta g})$ we get
$$
\int w|\nabla g|^2+\mathrm{Re}\int w\,g\,\overline{\Delta g}=\frac12\int w\,\Delta|g|^2 .
$$
It remains to move the Laplacian to $w$. Let $\rho_R(\xi)=\rho(\xi/R)$ be a smooth cutoff equal to $1$ for $|\xi|\le R$ and $0$ for $|\xi|\ge2R$, and apply Green's formula to $w\rho_R$ and $|g|^2$ on $|\xi|>\varepsilon$. On the sphere $|\xi|=\varepsilon$ the boundary terms are of size $\varepsilon^{2s+n-1}$ and $\varepsilon^{2s+n-2}$, and both tend to $0$. The terms in which a derivative falls on $\rho_R$ are bounded by a constant times $R^{-2}\int_{|\xi|>R}w|g|^2$, which tends to $0$ as $R\to\infty$. Since $\frac12\Delta w=s(2s+n-2)|\xi|^{2s-2}$, the right side equals $s(2s+n-2)K$. $\square$

Let $u$ be a real eigenfunction for $\lambda_1$ with $\int u^2=1$. Translating $\Omega$ changes no eigenvalue, so we may assume $\int x_iu^2=0$ for $i=1,\ldots,n$. Then each $x_iu\in X$ is orthogonal to $u$, and $a(x_iu,x_iu)\ge\lambda_2\int x_i^2u^2$. Put
$$
M=\int|x|^2u^2\,dx=\int|\nabla\hat u|^2\,d\xi .
$$
The eigenvalue equation gives $a(u,|x|^2u)=\lambda_1M$. Summing over $i$ and using Lemma \ref{lem.comm},
$$
(\lambda_2-\lambda_1)M\le s(2s+n-2)K . \tag{4}
$$
No information about the sign of $u$ or the multiplicity of $\lambda_1$ was used. The next lemma bounds $K/M$ in terms of $\lambda_1$.

```{=latex}
\begin{lemma}[Product inequality]\label{lem.prod}
For every $\beta>0$ the number $E(\beta)$ is finite, and $E(\beta)>0$ for all small $\beta>0$. Let $g\in H^1(\mathbb{R}^n)$ be complex-valued with $\int|g|^2=1$ and $B=\int|\xi|^{2s}|g|^2<\infty$. Put $M=\int|\nabla g|^2$ and $K=\int|\xi|^{2s-2}|g|^2$. If $E(\beta)>0$, then
\[
MB\ge\beta E(\beta)K .
\]
\end{lemma}
```

<!-- statement
id: lem.prod
label: PROVED
-->

*Proof of Lemma \ref{lem.prod}.* Suppose first that $s\ge1$. Then $|x|^{2s}-\beta|x|^{2s-2}$ is continuous and bounded below. Suppose next that $s<1$, so that $|x|^{2s-2}$ is singular at the origin and bounded away from it. For $n\ge3$ it is at most $\varepsilon|x|^{-2}+C_\varepsilon$ and Hardy's inequality applies. For $n=2$ it lies in $L^p+L^\infty$ for some $p>1$, and for $n=1$, where $s>1/2$, it lies in $L^1+L^\infty$. In every case $|x|^{2s-2}$ is form bounded with respect to $-\Delta$ with relative bound $0$. So for all $s$ the quadratic form
$$
Q_\beta(g)=\int|\nabla g|^2+|\xi|^{2s}|g|^2-\beta|\xi|^{2s-2}|g|^2
$$
is closed and bounded below on $\{g\in H^1:|\xi|^sg\in L^2\}$, and $E(\beta)$ is its infimum over normalized $g$. As an infimum of affine functions of $\beta$, $E$ is concave and finite, hence continuous on $[0,\infty)$ after extending the same bounds to a neighborhood of $0$. The operator $-\Delta+|x|^{2s}$ has a positive lowest eigenvalue, so $E(0)>0$, and $E(\beta)>0$ for small $\beta$.

Now let $g$ be as in the statement, and for $d>0$ put $g_d(\xi)=d^{n/2}g(d\xi)$, which is again normalized. Then
$$
d^2M+d^{-2s}B\ge\beta d^{2-2s}K+E(\beta).
$$
Choose $d$ with $d^{2s+2}=B/M$. Both terms on the left then have the same value $A$, and $A^2=d^{2-2s}MB$. Writing $k=d^{2-2s}K$ and using the inequality between arithmetic and geometric means,
$$
2A\ge\beta k+E(\beta)\ge2\bigl(\beta E(\beta)k\bigr)^{1/2}.
$$
Squaring gives $d^{2-2s}MB\ge\beta E(\beta)d^{2-2s}K$, which is the claim. $\square$

*Proof of Theorem \ref{thm.main}.* Lemma \ref{lem.prod} contains the statements about $E(\beta)$. Apply its inequality to $g=\hat u$, for which $B=a(u,u)=\lambda_1$. It gives $K/M\le\lambda_1/(\beta E(\beta))$, and (4) becomes $\lambda_2-\lambda_1\le s(2s+n-2)\lambda_1/(\beta E(\beta))$. $\square$

**Remark (order one half).** Let $s=1/2$ and $n\ge2$. Then for a suitable $\beta$ the bound of Theorem \ref{thm.main} is strictly smaller than the bound $(n+1)/(n-1)$ of [HY09]. To see this, let $t>0$ and $\beta=t^2$. Since $(|x|-t)^2\ge0$, we have $|x|\ge2t-t^2/|x|$, with equality only on the sphere $|x|=t$. Hence
$$
|x|-\frac{t^2}{|x|}\ge2t-\frac{2t^2}{|x|}.
$$
The lowest eigenvalue of $-\Delta-\gamma/|x|$ on $\mathbb{R}^n$ is $-\gamma^2/(n-1)^2$ for $\gamma>0$, with eigenfunction $e^{-\gamma|x|/(n-1)}$. With $\gamma=2t^2$ this gives
$$
E(t^2)>2t-\frac{4t^4}{(n-1)^2}.
$$
The inequality is strict because $E(t^2)$ is attained: the potential $|x|-t^2/|x|$ tends to infinity at infinity and its singular part is form bounded with relative bound $0$, so the operator has compact resolvent, and an eigenfunction does not vanish almost everywhere off a sphere. Now choose $t^3=(n-1)^2/4$. The right side becomes $t$, so $\beta E(\beta)>t^3=(n-1)^2/4$. The numerator in Theorem \ref{thm.main} is $s(2s+n-2)=(n-1)/2$, and therefore
$$
\frac{\lambda_2}{\lambda_1}\le1+\frac{n-1}{2\beta E(\beta)}<1+\frac{2}{n-1}=\frac{n+1}{n-1}.
$$

# Orders at least one {#sec.propc}

*Proof of Proposition \ref{prop.c}, inequality (1).* Let $u$, $M$ and $K$ be as in (4), and put $T=\int|\xi|^2|\hat u|^2$. The measure $|\hat u|^2d\xi$ has total mass one and $\int|\xi|^{2s}|\hat u|^2=\lambda_1$. For $s\ge1$, Hölder's inequality gives
$$
K\le\lambda_1^{(s-1)/s},\qquad T\le\lambda_1^{1/s}.
$$
The Heisenberg inequality gives $MT\ge n^2/4$. So $K/M\le\frac{4}{n^2}TK\le\frac{4}{n^2}\lambda_1$, and (4) becomes (1). $\square$

For the second statement we need the ground state of (3) and its dependence on $\beta$.

```{=latex}
\begin{lemma}[Ground state]\label{lem.ground}
Let $s\ge1$ and $\beta\ge0$. Then $E(\beta)$ is a simple eigenvalue of the operator (3), with a positive normalized eigenfunction $\psi_\beta$. The function $E$ is differentiable on $(0,\infty)$, and
\[
E'(\beta)=-\int_{\mathbb{R}^n}|x|^{2s-2}\psi_\beta^2\,dx .
\]
\end{lemma}
```

<!-- statement
id: lem.ground
label: PROVED
-->

*Proof of Lemma \ref{lem.ground}.* The potential $V_\beta=|x|^{2s}-\beta|x|^{2s-2}$ is continuous, bounded below, and tends to infinity at infinity. So the operator has compact resolvent, and $E(\beta)$ is an eigenvalue. If $\psi$ is a real normalized eigenfunction for $E(\beta)$, then $|\psi|$ has the same energy, so it is also a minimizer and an eigenfunction. Since $V_\beta$ is locally bounded, Harnack's inequality shows $|\psi|>0$ everywhere. Thus every real eigenfunction has constant sign; two orthogonal ones cannot both have constant sign, and $E(\beta)$ is simple. The form domain $\{g\in H^1:|x|^sg\in L^2\}$ does not depend on $\beta$, and $|x|^{2s-2}$ is form bounded with relative bound $0$ with respect to $-\Delta+|x|^{2s}$. The operators (3) therefore form an analytic family of type (B) in the sense of Kato, and the simple eigenvalue $E(\beta)$ is analytic in $\beta$. The Feynman-Hellmann formula gives its derivative. $\square$

*Proof of Proposition \ref{prop.c}, second statement.* The function $\beta E(\beta)$ tends to $0$ as $\beta\to0^+$ and is positive for small $\beta$. It is negative for large $\beta$, since a fixed trial function $g$ gives $E(\beta)\le Q_0(g)-\beta\int|x|^{2s-2}g^2$. So it has a positive maximum at some $\beta_0>0$. Let $\psi=\psi_{\beta_0}$ and
$$
M=\int|\nabla\psi|^2,\quad B=\int|x|^{2s}\psi^2,\quad K=\int|x|^{2s-2}\psi^2,\quad T=\int|x|^2\psi^2 .
$$
At the maximum $E(\beta_0)+\beta_0E'(\beta_0)=0$, so $E(\beta_0)=\beta_0K$ by Lemma \ref{lem.ground}. The energy of $d^{n/2}\psi(dx)$ is $d^2M+d^{-2s}B-\beta_0d^{2-2s}K$ and is smallest at $d=1$, so $M=sB+(1-s)\beta_0K$. Also $M+B-\beta_0K=E(\beta_0)=\beta_0K$, that is, $M+B=2\beta_0K$. Solving the two equations gives $M=B=\beta_0K$, and therefore
$$
MB=\beta_0^2K^2=\beta_0E(\beta_0)K .
$$
On the other hand, Hölder's inequality gives $T\le B^{1/s}$ and $K\le B^{(s-1)/s}$, so with the Heisenberg inequality
$$
MB=M\,B^{1/s}\,B^{(s-1)/s}\ge MTK\ge\frac{n^2}{4}K .
$$
Since $K>0$, it follows that $\beta_0E(\beta_0)\ge n^2/4$. $\square$

# Certified values for orders 5/2, 3 and 4 {#sec.values}

To use Theorem \ref{thm.main} one needs a proved positive lower bound for $E(\beta)$. The following standard comparison, due in this form to Barta [Bar37], supplies it.

```{=latex}
\begin{lemma}[Positive supersolution]\label{lem.barta}
Let $s\ge1$, $\beta>0$ and $V=|x|^{2s}-\beta|x|^{2s-2}$. If $\psi>0$ is a $C^2$ function on $\mathbb{R}^n$ with $-\Delta\psi+V\psi\ge E_0\psi$, then $E(\beta)\ge E_0$.
\end{lemma}
```

<!-- statement
id: lem.barta
label: PROVED
-->

*Proof of Lemma \ref{lem.barta}.* Since $V$ is locally bounded and bounded below, $C_c^\infty(\mathbb{R}^n)$ is dense in the form domain. For real $\varphi\in C_c^\infty(\mathbb{R}^n)$ write $\varphi=\psi\eta$ with $\eta\in C_c^2(\mathbb{R}^n)$. Integration by parts gives
$$
\int|\nabla\varphi|^2+V\varphi^2=\int\psi^2|\nabla\eta|^2+\int\frac{-\Delta\psi+V\psi}{\psi}\,\varphi^2\ge E_0\int\varphi^2. \qquad\square
$$

*Proof of Theorem \ref{thm.values}.* We use $\psi(x)=p(r)e^{-q(r)}$ with $r=|x|$ and real polynomials $p,q$ with $p'(0)=q'(0)=0$. Such a function is $C^2$ on $\mathbb{R}^n$. The hypothesis of Lemma \ref{lem.barta} holds if $p>0$ and $G\ge0$ on $[0,\infty)$, where
$$
G=-p''+2q'p'+(q''-q'^2)p-(n-1)\frac{p'-q'p}{r}+\bigl(r^{2s}-\beta r^{2s-2}-E_0\bigr)p . \tag{5}
$$
Since $p'(0)=q'(0)=0$ and $2s$ is an integer, $G$ is a polynomial in $r$ with rational coefficients. We take
$$
q=\frac{r^4}{4}-\frac{\beta r^2}{4}\ (s=3),\qquad q'=\frac r2+r^3\ (s=4),\qquad q'=r^2\ (s=5/2).
$$
The polynomials $p$ have rational coefficients and degree $12$ in $r$ for $s=3$ and $s=4$, and degree $7$ for $s=5/2$. They are listed in the code. For each row of Table 1, with $\beta$ and $E_0$ as given there, the program of Section \ref{sec.cert} proves that $p>0$ and $G>0$ on $[0,\infty)$. So $E(\beta)\ge E_0>0$, and Theorem \ref{thm.main} gives the bound $1+s(2s+n-2)/(\beta E_0)$, which is the rational number in the table. $\square$

Figure \ref{fig.values} shows the nine bounds next to the right side of (1). The gain is largest in low dimension and grows with the order.

![The nine certified bounds of Theorem \ref{thm.values} (filled circles) and the right side of (1) (open squares) for the same $s$ and $n$. Both are proved upper bounds for $\lambda_2/\lambda_1$ on every bounded open set. The horizontal axis is logarithmic.](figures/universal_bounds.pdf){#fig.values width=85%}

<!-- audio-description
Nine rows, one for each pair of order s (5/2, 3 and 4) and dimension n (2, 3 and 4), over a logarithmic horizontal axis. In each row a filled circle marks the new certified bound and an open square to its right marks the right side of (1). The gap is widest for s equal to 4 in dimension 2, where the values are about 12.1 and 33, and narrowest for s equal to 5/2 in dimension 4, where they are about 3.8 and 5.4.
-->

The table values come from convenient rational choices of $\beta$.

# The counterexamples {#sec.counter}

For $0<s<1$ and real $v\in H^s(\mathbb{R}^N)$ we use the double integral formula
$$
a(v,v)=\frac{C_{N,s}}{2}\iint\frac{(v(x)-v(y))^2}{|x-y|^{N+2s}}\,dx\,dy,\qquad C_{N,s}>0, \tag{6}
$$
and the bilinear form that goes with it.

*Proof of Theorem \ref{thm.one}.* For $n=1$ the number under the root in (2) is $4s(2s-1)\lambda_1$. If $s=1/m$ with $m\ge3$, it is negative. The right side of (1) is then $1+4s(2s-1)<1$, while $\lambda_2/\lambda_1\ge1$, so (1) is false.

Let $s=1/2$. The number under the root is $0$, so (2) asserts $\lambda_2=\lambda_1$. We show that $\lambda_1$ is simple. If $v$ takes both signs on sets of positive measure, then (6) gives $a(|v|,|v|)<a(v,v)$, because the kernel is strictly positive and $\bigl||v(x)|-|v(y)|\bigr|<|v(x)-v(y)|$ when $v(x)v(y)<0$. So a real eigenfunction for $\lambda_1$ cannot change sign. If $\lambda_1$ were not simple, there would be two orthogonal eigenfunctions, which we may take nonnegative. Their supports would be disjoint up to a null set, and their difference would be an eigenfunction for $\lambda_1$ that changes sign. This is a contradiction. The argument does not require $\Omega$ to be connected. $\square$

The proof of Theorem \ref{thm.ball} bounds $\lambda_2$ from below and $\lambda_1$ from above on the unit ball. The lower bound uses the nonlocal version of Lemma \ref{lem.barta}. Write $B^N$ for the unit ball of $\mathbb{R}^N$.

```{=latex}
\begin{lemma}[Nonlocal supersolution]\label{lem.nonlocal}
Let $0<s<1$ and $\varphi(x)=(1-|x|^2)_+^s\,p(x)$ with a polynomial $p>0$ on $\overline{B^N}$. Suppose that $(-\Delta)^s\varphi=f$ in $B^N$ with $f$ continuous on $\overline{B^N}$ and $f\ge\Lambda\varphi$. Then the lowest eigenvalue of the restricted fractional Laplacian on $B^N$ is at least $\Lambda$.
\end{lemma}
```

<!-- statement
id: lem.nonlocal
label: PROVED
-->

*Proof of Lemma \ref{lem.nonlocal}.* The function $\varphi$ lies in $H^s(\mathbb{R}^N)$, vanishes outside $B^N$, and is smooth and positive inside. Let $v\in C_c^\infty(B^N)$ be real. Then $v^2/\varphi\in C_c^\infty(B^N)$, and testing the equation with it gives $a(\varphi,v^2/\varphi)=\int fv^2/\varphi$. For $x,y\in B^N$, expanding the squares gives
$$
\begin{aligned}
(v(x)-v(y))^2&-(\varphi(x)-\varphi(y))\Bigl(\frac{v(x)^2}{\varphi(x)}-\frac{v(y)^2}{\varphi(y)}\Bigr)\\
&=\varphi(x)\varphi(y)\Bigl(\frac{v(x)}{\varphi(x)}-\frac{v(y)}{\varphi(y)}\Bigr)^2\ge0 .
\end{aligned}
$$
If $y\notin B^N$, then $v(y)=\varphi(y)=0$, and with $v(y)^2/\varphi(y)$ read as $0$ the left side is $v(x)^2-v(x)^2=0$; the same holds with $x$ and $y$ exchanged. Integrating against the kernel in (6),
$$
a(v,v)\ge a\Bigl(\varphi,\frac{v^2}{\varphi}\Bigr)=\int_{B^N}\frac{f}{\varphi}\,v^2\ge\Lambda\int v^2 .
$$
Since $C_c^\infty(B^N)$ is dense in the form domain, the claim follows. $\square$

Next we need the second eigenvalue of the ball. Benedikt, Bobkov, Dhara and Girg [BBDG22, Theorem 1.1] proved that for $n\ge2$ and all $s\in(0,1)$ the number $\lambda_2(B^n)$ is the lowest eigenvalue with an eigenfunction antisymmetric in $x_1$, and that it lies strictly below every eigenvalue after the first that has a radial eigenfunction. By the separation of variables in [DKK17a, Proposition 1], $\lambda_2(B^n)$ then has an eigenfunction of the form $x_1g(|x|)$. The nonradiality was first shown by Bañuelos and Kulczycki [BK04] for $n=1$ and $s=1/2$, and then by Dyda, Kuznetsov and Kwaśnicki [DKK17a] for $n\le2$ and all $s\in(0,1)$. Fall, Feulefack, Temgoua and Weth [FFTW20] proved it for all $n$ and $s\in(0,1)$ by a Morse index argument.

```{=latex}
\begin{lemma}[Dimension shift]\label{lem.shift}
Let $n\ge2$ and $0<s<1$. If the lowest eigenvalue on $B^{n+2}$ is at least $\Lambda$, then $\lambda_2(B^n)\ge\Lambda$.
\end{lemma}
```

<!-- statement
id: lem.shift
label: PROVED
-->

*Proof of Lemma \ref{lem.shift}.* Let $x_1g(|x|)$ be an eigenfunction for $\lambda_2(B^n)$. By the Hecke-Bochner formula its Fourier transform in $\mathbb{R}^n$ is $-i\,\xi_1\,(\mathcal{F}_{n+2}g)(|\xi|)$, where $\mathcal{F}_{n+2}g$ is the transform of $g(|x|)$ as a radial function on $\mathbb{R}^{n+2}$. Integrating $\xi_1^2$ over spheres turns the measure $d\xi$ on $\mathbb{R}^n$ into a constant multiple of the radial measure of $\mathbb{R}^{n+2}$, and the same constant appears for $x_1^2$. So the form $a$ and the $L^2$ norm of $x_1g$ in dimension $n$ are the same multiple of those of $g$ in dimension $n+2$. Hence $\lambda_2(B^n)$ equals the Rayleigh quotient of a nonzero function in the form domain of $B^{n+2}$, and it is at least $\Lambda$. $\square$

**An explicit basis.** Put $t=|x|^2$ and $h=N/2$, and let $P_k(t)=k!\,P_k^{(s,h-1)}(2t-1)$, where $P_k^{(s,h-1)}$ is the Jacobi polynomial. Write $(c)_k=c(c+1)\cdots(c+k-1)$. Dyda, Kuznetsov and Kwaśnicki [DKK17b] proved that in $B^N$
$$
(-\Delta)^s\bigl[(1-t)_+^sP_k\bigr]=\mu_0(N)\,m_k\,P_k,\qquad m_k=\frac{(1+s)_k\,(h+s)_k}{k!\,(h)_k}, \tag{7}
$$
where
$$
\mu_0(N)=\frac{2^{2s}\,\Gamma(1+s)\,\Gamma(N/2+s)}{\Gamma(N/2)},\qquad\frac{\mu_0(n+2)}{\mu_0(n)}=1+\frac{2s}{n}.
$$
In particular $P_0=1$, $m_0=1$ and $P_1=(s+1)-(s+1+h)(1-t)$.

*Proof of Theorem \ref{thm.ball}.* It is enough to refute (1), because (2) implies (1).

*Lower bound for $\lambda_2$.* Take $N=n+2$ and $\varphi=(1-t)_+^s\sum_kc_kP_k$ with $c_0=1$ and polynomials $c_k=c_k(s)$. Let $T_J(t)$ be the Taylor polynomial of $(1-t)^s$ at $t=0$ of degree $J$. For $0<s<1$ all omitted Taylor terms are negative, so $T_J\ge(1-t)^s$ on $[0,1]$. Suppose that a polynomial $L=L(s)>0$ satisfies
$$
\sum_kc_kP_k>0\quad\text{and}\quad\sum_kc_kP_k\,(m_k-L\,T_J)\ge0\qquad\text{for }0\le t\le1. \tag{8}
$$
Then (7) gives $(-\Delta)^s\varphi=\mu_0(n+2)\sum_kc_km_kP_k\ge\mu_0(n+2)L\varphi$, and Lemmas \ref{lem.nonlocal} and \ref{lem.shift} give $\lambda_2\ge\mu_0(n+2)L$.

*Upper bound for $\lambda_1$.* Now take $N=n$, so $h=n/2$, and use the trial function $(1-t)_+^s(1+\alpha P_1)$ with a polynomial $\alpha=\alpha(s)$. By (7) its Rayleigh quotient gives $\lambda_1\le\mu_0(n)U$ with
$$
U=\frac{\int_0^1(1-t)^s(1+\alpha P_1)(1+\alpha m_1P_1)\,t^{h-1}dt}{\int_0^1(1-t)^{2s}(1+\alpha P_1)^2\,t^{h-1}dt}.
$$
For even $n$ this is a rational function of $s$.

*Comparison.* Together, $\lambda_2/\lambda_1\ge(1+2s/n)L/U$. So (1) is false as soon as
$$
\Bigl(1+\frac{2s}{n}\Bigr)L(s)>\Bigl(1+\frac{4s(n+2s-2)}{n^2}\Bigr)U(s). \tag{9}
$$
We use the polynomials in Table 2, with $J=6$ for $n=2$ and $J=16$ for $n=4$. The program of Section \ref{sec.cert} proves (8) and (9) for all $s$ in $(0,3/5]$ when $n=2$ and for all $s$ in $(0,1/3]$ when $n=4$. $\square$

| | $n=2$ | $n=4$ |
|:--|:----------------|:----------------------|
| $L$ | $1+0.32s+0.81s^2$ | $1+1.126s+0.202s^2+0.024s^3$ |
| $\alpha$ | $-0.57+0.91s-0.6s^2$ | $-0.7+1.06s-0.83s^2$ |
| $c_1$ | $-0.85+1.66s-1.24s^2$ | $-0.76+0.456s+2.61s^2-5s^3$ |
| $c_2$ | $0.14-0.5s+0.49s^2$ | $0.071+0.158s-1.676s^2+2.706s^3$ |
| $c_3$ | none | $0.001-0.096s+0.524s^2-0.783s^3$ |

: The polynomials used in the proof of Theorem \ref{thm.ball}. All coefficients are exact decimals.

Table 3 gives the lower bound $(1+2s/n)L/U$ at some orders of the form $1/m$ and at $s=3/5$.

| $n$ | $s$ | $\lambda_2/\lambda_1$ on the ball is at least | right side of (1) |
|:--|:--|:----------|:----------|
| 2 | $3/5$ | 1.801558 | 1.72 |
| 2 | $1/2$ | 1.600214 | 1.5 |
| 2 | $1/3$ | 1.329353 | 1.222223 |
| 2 | $1/4$ | 1.221941 | 1.125 |
| 2 | $1/10$ | 1.071585 | 1.02 |
| 4 | $1/3$ | 1.234135 | 1.222223 |
| 4 | $1/4$ | 1.169050 | 1.15625 |
| 4 | $1/5$ | 1.132096 | 1.12 |
| 4 | $1/10$ | 1.062890 | 1.055 |

: Certified lower bounds for the ratio on the unit ball, rounded down, and the right side of (1), rounded up.

As a check on the normalization, for $n=2$ and $s=1/2$ one has $\mu_0(2)=\pi/2$ and $\mu_0(2)U\approx2.006$, which agrees with the known value of $\lambda_1$ for the disc [DKK17a].

# The step that fails {#sec.gap}

The operator in [Zen22] is the restricted fractional Laplacian used here. In our notation, equation (3.3) in the proof of Lemma 3.1 there asserts
$$
\sum_{i=1}^n\bigl[a(x_iu,x_iu)-\mathrm{Re}\,a(u,x_i^2u)\bigr]=s(n+2s-2)\,\lambda_1^{(s-1)/s}
$$
for a normalized eigenfunction $u$. By Lemma \ref{lem.comm} the left side is $s(n+2s-2)K$, so the assertion is $K=\lambda_1^{(s-1)/s}$. The argument given there treats the Fourier multiplier $|\xi|^{2s-2}$ as if it were a power of the operator on $\Omega$, and these are different operators.

Let $0<s<1$ and $2s+n-2>0$, and put $Y=|\xi|^{2s}$. Under the probability measure $|\hat u|^2d\xi$ the mean of $Y$ is $\lambda_1$, and $K$ is the mean of $Y^{-(1-s)/s}$. This is a strictly convex function of $Y$, and $Y$ is not constant. Jensen's inequality therefore gives
$$
K>\lambda_1^{(s-1)/s}
$$
for every $\Omega$. The identity is never true in this range, and the error has the unfavorable sign: the commutator term is larger than the argument assumes. For $s\ge1$ the inequality is reversed, $K\le\lambda_1^{(s-1)/s}$, which is the direction the proof of (1) needs. That is why (1) survives for $s\ge1$.

Correcting equation (3.3) alone would not repair the proof for $s<1$. The end of Lemma 3.1 there, inequality (3.7), bounds $K$ from above by $\lambda_1^{(s-1)/s}$, which is the false direction. The proof of Theorem 1.1 there also uses, at (3.16), the upper bound $\lambda_1^{1/s}$ for $\int_\Omega|\nabla u|^2dx$. For $0<s<1$ Jensen's inequality gives the reverse inequality, and for $s\le1/2$ this integral need not be finite.

# The computer-assisted part {#sec.cert}

Two proofs above rest on finitely many polynomial inequalities, (8) and (9) for Theorem \ref{thm.ball} and the positivity of $p$ and $G$ for Theorem \ref{thm.values}. A single C program proves them. A real number is represented by an interval whose endpoints are integers divided by $2^{48}$. Every operation is carried out in 128-bit integer arithmetic and rounded outward, and the program stops if an intermediate value could overflow. It uses no floating-point arithmetic and no mathematical library.

*Inequalities (8) and (9).* At $s=0$ one has $m_k=L=T_J=1$, so the second inequality in (8) and inequality (9) become equalities. The program therefore encloses the difference of the two sides divided by $s$, using the mean value theorem in $s$, and proves that this quotient is positive on the closed interval of $s$, including $s=0$. It does so by repeated bisection of the parameter rectangle. For $n=2$ it uses 11544 cells for (8) and 36 for (9); for $n=4$ it uses 88999 and 112.

*Positivity on a half-line.* For $s=3$ and $s=4$ the polynomials are polynomials in $r^2$, and for $s=5/2$ in $r$. On a bounded interval $[0,R]$ positivity is proved by bisection. For the rest, the program checks that all Taylor coefficients at $R$ are positive. Here $R=8$ in the variable $r^2$ and $R=4$ in the variable $r$.

The program also runs eleven altered certificates, two for (8) and nine for Table 1, in which a claimed constant has been made too strong, and confirms that it rejects each of them. A second program, written separately in Python with exact rational arithmetic, rechecks the certificates by a different method: it counts real roots with Sturm sequences. It confirms $p>0$ and $G>0$ on $[0,\infty)$ for all nine rows of Table 1, inequality (9) on the full range of $s$, and (8) at each order $s$ in Table 3. It also rejects thirteen altered inputs, two of them for (9).

# Concluding remarks {#sec.concl}

Inequality (1) is false for the restricted fractional Laplacian in dimension one at $s=1/2$, on every bounded open set, and on balls in dimensions two and four for the ranges of $s$ in Theorem \ref{thm.ball}. Inequality (2), stated in [Zen22] for $s=1/m$ with $m\ge2$ and for rational $s>1/2$, is therefore false in each of these cases in which $s$ is one of those orders. Theorem \ref{thm.main} gives a universal bound on $\lambda_2/\lambda_1$ for every real order with $2s+n>2$, and for $s\ge1$ it is at least as strong as (1) after optimizing in $\beta$.

The mechanism is the commutator identity of Lemma \ref{lem.comm}. It produces the Fourier moment $K$ of order $2s-2$ of the first eigenfunction. For $s\ge1$ this moment is controlled by $\lambda_1$ through Hölder's inequality. For $s<1$ it is a negative moment and can be large, so $\lambda_1$ alone does not control it. The product inequality of Lemma \ref{lem.prod} controls $K$ by $\lambda_1$ and the spread $M$ together, and the constant is given by the Schrödinger operator (3).

In the setting of Payne, Pólya and Weinberger, $s=1$, that operator is the harmonic oscillator, and the bound is theirs. At $s=1$ the bound is not sharp: Ashbaugh and Benguria showed that the best constant is smaller and is attained by the ball.

The counterexamples cover the stated dimensions and orders only. They say nothing about (2) in other dimensions, or about orders above $3/5$ for $n=2$ and above $1/3$ for $n=4$. The spectral fractional Laplacian, the power $s$ of the Dirichlet Laplacian, is a different operator and is not treated here.

# Code and data {#sec.code .unnumbered}

The interval program is `code/eig_ratio_certifier.c`, and its complete output is `code/expected_output.txt`. The exact recheck is `code/crosscheck_sturm.py`, which needs Python 3 with SymPy. The command `python3 code/run_all.py` compiles the C program with GCC at optimization levels `-O0` and `-O2`, compares both outputs with the committed file byte by byte, checks that the compiled program contains no floating-point arithmetic instructions, and compares the output of the recheck with `code/expected_crosscheck.txt`. It takes under a minute on one processor core and ends with the line `ALL PASS`. The script `code/replay_check.sh` counts the fused multiply-add and square root instructions in both compiled programs; there are none, as recorded in `code/replay_record.txt`. The figures are drawn by the scripts in `figures/`. The code and data are archived at https://github.com/mik-tf/fractional-laplacian-eigenvalue-ratios (DOI: 10.5281/zenodo.25619367).

# Use of AI {#sec.ai .unnumbered}

Claude (Anthropic), Gemini (Google) and Grok (xAI) were used in December 2026, under the author's direction, for exploratory computation, derivations, code, checks, literature search and drafting.

# References {#sec.refs .unnumbered}

\setlength{\parskip}{0.5\baselineskip}

[AB92] M. S. Ashbaugh and R. D. Benguria, *A sharp bound for the ratio of the first two eigenvalues of Dirichlet Laplacians and extensions*, Annals of Mathematics 135 (1992), no. 3, 601-628. https://doi.org/10.2307/2946578

[Bar37] J. Barta, *Sur la vibration fondamentale d'une membrane*, Comptes Rendus de l'Académie des Sciences 204 (1937), 472-473.

[BBDG22] J. Benedikt, V. Bobkov, R. N. Dhara and P. Girg, *Nonradiality of second eigenfunctions of the fractional Laplacian in a ball*, Proceedings of the American Mathematical Society 150 (2022), no. 12, 5335-5348. https://doi.org/10.1090/proc/16062

[BK04] R. Bañuelos and T. Kulczycki, *The Cauchy process and the Steklov problem*, Journal of Functional Analysis 211 (2004), no. 2, 355-423. https://doi.org/10.1016/j.jfa.2004.02.005

[CZ17] H. Chen and A. Zeng, *Universal inequality and upper bounds of eigenvalues for non-integer poly-Laplacian on a bounded domain*, Calculus of Variations and Partial Differential Equations 56 (2017), no. 5, article 131. https://doi.org/10.1007/s00526-017-1220-y

[DKK17a] B. Dyda, A. Kuznetsov and M. Kwaśnicki, *Eigenvalues of the fractional Laplace operator in the unit ball*, Journal of the London Mathematical Society 95 (2017), no. 2, 500-518. https://doi.org/10.1112/jlms.12024

[DKK17b] B. Dyda, A. Kuznetsov and M. Kwaśnicki, *Fractional Laplace operator and Meijer G-function*, Constructive Approximation 45 (2017), no. 3, 427-448. https://doi.org/10.1007/s00365-016-9336-4

[FFTW20] M. M. Fall, P. A. Feulefack, R. Y. Temgoua and T. Weth, *Morse index versus radial symmetry for fractional Dirichlet problems*, Advances in Mathematics 384 (2021), article 107728. https://doi.org/10.1016/j.aim.2021.107728 [arXiv:2002.09793](https://arxiv.org/abs/2002.09793)

[HY09] E. M. Harrell and S. Yildirim Yolcu, *Eigenvalue inequalities for Klein-Gordon operators*, Journal of Functional Analysis 256 (2009), no. 12, 3977-3995. https://doi.org/10.1016/j.jfa.2008.12.008

[JLWX11] J. Jost, X. Li-Jost, Q. Wang and C. Xia, *Universal bounds for eigenvalues of the polyharmonic operators*, Transactions of the American Mathematical Society 363 (2011), no. 4, 1821-1854. https://doi.org/10.1090/S0002-9947-2010-05147-5

[PPW56] L. E. Payne, G. Pólya and H. F. Weinberger, *On the ratio of consecutive eigenvalues*, Journal of Mathematics and Physics 35 (1956), 289-298. https://doi.org/10.1002/sapm1956351289

\Needspace{5\baselineskip}

[Tan26] T. Tanaka, *Closed-form upper bounds in every dimension for the ratio of the first two eigenvalues of the buckling and clamped plate problems*, preprint (2026).\
https://hexagonmath.org/abs/2612.00376v1

[Zen22] L. Zeng, *Universal bounds for fractional Laplacian on a bounded open domain in $\mathbb{R}^n$*, Annales Henri Poincaré 24 (2023), no. 5, 1597-1615. https://doi.org/10.1007/s00023-022-01256-z. [arXiv:2109.11202v2](https://arxiv.org/abs/2109.11202v2)
