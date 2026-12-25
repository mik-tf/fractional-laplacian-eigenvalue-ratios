---
title: "How Far Apart Can the First Two Tones Be?"
description: "An introduction, in words, to universal inequalities for the first two eigenvalues of the restricted fractional Laplacian: one published inequality that fails, and a corrected one that holds."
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
header_title: "The first two tones"
header-includes:
  - \usepackage{float}
  - \floatplacement{figure}{H}
  - \AtBeginDocument{\everymath{}}
  - \AtBeginDocument{\postdisplaypenalty=10000}
---

**Abstract.** The second tone of a drum can never sit too high above the first, whatever the shape of the drum. A published inequality extends that universal rule to fractional powers of the Laplacian, yet one line of arithmetic on an interval, together with a computer-certified check on balls in two and four dimensions, shows the published formula cannot always hold. This introduction explains, in plain language, what a universal eigenvalue bound is, why the published formula breaks down, why it remains true from order one upward, and what analytic bound holds for every real order $s>0$ in dimension $n$ with $2s+n>2$, along with nine computer-certified values. It accompanies the research paper *Universal Bounds for the Ratio of the First Two Eigenvalues of Restricted Fractional Laplacians* [Per26].

**Keywords.** fractional Laplacian; eigenvalue ratio; universal inequality; interval arithmetic; introductory text.

*Version 1.0.1, 2026-12-25. DOI: [10.5281/zenodo.25619367](https://doi.org/10.5281/zenodo.25619367). CC BY 4.0.*

# Two tones of a drum {#sec.drum}

**The tones.** Stretch a membrane over a frame and strike it. It sounds a list of pure tones. Each tone belongs to a number, an *eigenvalue* $\lambda$ of the Laplace operator, which is the square of the frequency when units are chosen well. We list the eigenvalues in increasing order: $\lambda_1$ for the lowest tone, $\lambda_2$ for the next, and so on.

The numbers depend on the shape of the frame. A small drum sounds higher than a large one. The quotient $\lambda_2/\lambda_1$ does not depend on the size, only on the shape. Can the shape make it as large as we like?

**A bound for every shape.** In 1956 Payne, Pólya and Weinberger [PPW56] proved that it cannot. For every drum in the plane, $\lambda_2$ is at most $3$ times $\lambda_1$. In dimension $n$ the same argument gives
$$
\frac{\lambda_2}{\lambda_1}\le1+\frac4n .
$$
A bound of this kind is called *universal*, because the shape does not appear in it. The best possible constant came much later: Ashbaugh and Benguria [AB92] proved that the quotient is largest for the round ball.

**Changing the operator.** The Laplace operator has a family of relatives, one for each positive number $s$, called the *order*. The order $s=1$ is the ordinary Laplace operator. The order $s=2$ describes the vibrations of a stiff plate that is clamped at its edge. For $s$ between $0$ and $1$ the operator describes a particle that moves by jumps and disappears when it leaves the region; then $\lambda_1$ is the rate at which the chance of survival decays. The paper studies all these operators at once. Their common name is the *restricted fractional Laplacian*: restricted, because the functions vanish outside the region.

# An inequality that fails {#sec.fails}

**The claim.** For whole numbers $s$, a universal bound is known, and a proof is in the work of Jost, Li-Jost, Wang and Xia [JLWX11]:
$$
\frac{\lambda_2}{\lambda_1}\le1+\frac{4s(n+2s-2)}{n^2}. \tag{1}
$$
For $s=1$ it is the bound $1+4/n$ again. For the order $s=1/2$, in dimension two or more, Harrell and Yildirim Yolcu [HY09] proved a different universal bound, $\lambda_2/\lambda_1\le(n+1)/(n-1)$. It is correct, and in the plane it gives $3$. Zeng [Zen22] published an inequality for fractional orders that would give formula (1) for $s=1/2$, $1/3$, $1/4$ and so on, and for every rational $s$ above $1/2$.

**One line of arithmetic.** Put $n=1$ and $s=1/2$ into formula (1). The factor $n+2s-2$ is $1+1-2=0$, so the right side is $1$. The formula then says that $\lambda_2$ is no larger than $\lambda_1$. But for orders $s$ between $0$ and $1$ the lowest eigenvalue is simple: $\lambda_2$ is strictly larger than $\lambda_1$. So the formula is false for every region on the line.

**Balls in two and four dimensions.** One might hope that dimension one is an exception. It is not. For the disc and $s=1/2$ the formula allows at most $1.5$, and the true quotient is more than $1.6$. The paper proves this kind of violation on the disc for every order up to $3/5$, and on the ball in four dimensions for every order up to $1/3$. Figure 1 shows both cases.

![The quotient of the first two eigenvalues on the ball in dimension $n=2$ (left) and $n=4$ (right). The solid curve is a proved lower bound for the true quotient. The dashed curve is the largest value that the published formula allows. The solid curve is above the dashed one at every order shown.](../figures/ball_ratio.png){width=88%}

A picture is not a proof, since a curve on paper is drawn from finitely many points. The proof cuts the range of orders into small pieces and checks each whole piece with *interval arithmetic*. Here a number is replaced by a lower and an upper bound, each a whole number divided by $2^{48}$, and every rounding step moves the bounds outward. If the inequality holds for the enclosure, it holds for every order in the piece.

# What goes wrong, and the repair {#sec.repair}

**A hidden average.** The proof for whole numbers starts from the first *eigenfunction*, the shape in which the membrane vibrates at its lowest tone. It multiplies this shape by a coordinate and uses the result as a *trial function* for the second tone: a guess at the second shape, whose energy gives an upper bound for $\lambda_2$. The computation produces an average: the mean of the frequency raised to the power $2s-2$. When $s$ is at least $1$, the power is not negative, and the average is controlled by $\lambda_1$. When $s$ is less than $1$, the power is negative. Then low frequencies dominate, the average can be large, and $\lambda_1$ alone does not control it.

**A second quantity.** The way out is to look at how widely the first eigenfunction is spread in space. The uncertainty principle links spread and frequency. A function with a large average of this kind must be spread out, and a widely spread function makes the trial function better. The two effects work against each other, and the worst case is a balance between them.

That balance is itself a question about a lowest eigenvalue, for an operator that does not involve the region at all. For a positive number $\beta$ it is
$$
-\Delta+|x|^{2s}-\beta|x|^{2s-2}.
$$
Here $\Delta$ is the Laplace operator on the whole space, so $-\Delta$ measures the energy of motion, and $|x|$ is the distance from the point $x$ to a fixed origin. Write $E(\beta)$ for the lowest eigenvalue of this operator. The main theorem is short.

**Theorem.** *Let $s>0$ be real with $2s+n>2$. For every bounded open region in dimension $n$, and every $\beta>0$ with $E(\beta)>0$,*
$$
\frac{\lambda_2}{\lambda_1}\le1+\frac{s(2s+n-2)}{\beta\,E(\beta)} .
$$

For $s=1$ this operator is, up to the constant $\beta$, the harmonic oscillator of quantum mechanics, which describes a particle held by a spring. Its lowest eigenvalue is $n-\beta$, the best choice is $\beta=n/2$, and the theorem returns the bound $1+4/n$ of Payne, Pólya and Weinberger.

**Numbers.** To use the theorem one needs only a lower bound for $E(\beta)$, and a computer can prove such a bound with whole-number arithmetic. For $s=3$ in the plane the older formula gives $19$, and the theorem gives less than $8.56$. The paper lists nine such values, for the orders $5/2$, $3$ and $4$ in dimensions two, three and four.

# What is proved and what is not {#sec.scope}

Formula (1) is shown to fail on every region of the line at order $1/2$, and on balls in dimensions two and four for the orders in Figure 1; Zeng's published inequality therefore fails at every order in those ranges that it covers. The paper makes no claim about it in other dimensions. For orders $s\ge1$ formula (1) is correct for every real $s$, and the paper proves this too.

For the order $1/2$ in dimension two or more, the theorem is not the first universal bound. The paper shows that, with a suitable $\beta$, it always gives a smaller number than the earlier bound $(n+1)/(n-1)$ of Harrell and Yildirim Yolcu.

The new bound is universal, but it is not claimed to be the best possible. At $s=1$ it is known not to be the best, since the sharp constant of Ashbaugh and Benguria is smaller.

# Use of AI {-}

Claude (Anthropic), Gemini (Google) and Grok (xAI) were used in December 2026, under the author's direction, for drafting, figures and checks.

# Read the research paper {-}

The statements, the proofs, the certified values and the code are in the preprint *Universal Bounds for the Ratio of the First Two Eigenvalues of Restricted Fractional Laplacians* [Per26].

# References {-}

[AB92] M. S. Ashbaugh and R. D. Benguria, *A sharp bound for the ratio of the first two eigenvalues of Dirichlet Laplacians and extensions*, Annals of Mathematics 135 (1992), no. 3, 601-628. https://doi.org/10.2307/2946578

[HY09] E. M. Harrell and S. Yildirim Yolcu, *Eigenvalue inequalities for Klein-Gordon operators*, Journal of Functional Analysis 256 (2009), no. 12, 3977-3995. https://doi.org/10.1016/j.jfa.2008.12.008

[JLWX11] J. Jost, X. Li-Jost, Q. Wang and C. Xia, *Universal bounds for eigenvalues of the polyharmonic operators*, Transactions of the American Mathematical Society 363 (2011), no. 4, 1821-1854. https://doi.org/10.1090/S0002-9947-2010-05147-5

[Per26] M. Perreault, *Universal Bounds for the Ratio of the First Two Eigenvalues of Restricted Fractional Laplacians*, Preprint, 2026.

[PPW56] L. E. Payne, G. Pólya and H. F. Weinberger, *On the ratio of consecutive eigenvalues*, Journal of Mathematics and Physics 35 (1956), 289-298. https://doi.org/10.1002/sapm1956351289

[Zen22] L. Zeng, *Universal bounds for fractional Laplacian on a bounded open domain in $\mathbb{R}^n$*, Annales Henri Poincaré 24 (2023), no. 5, 1597-1615. https://doi.org/10.1007/s00023-022-01256-z
