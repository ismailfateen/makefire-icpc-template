/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Wikipedia (Pell's equation)
 * Description: Smallest positive solution of $x^2 - D y^2 = s$, $s = \pm 1$,
 *  $D > 0$ not a square, via the continued fraction of $\sqrt D$ (uses
 *  $p_k^2 - D q_k^2 = (-1)^{k+1} d_{k+1}$). Returns \{0, 0\} if $s = -1$ has
 *  no solution (period of $\sqrt D$ even). All solutions of $s = 1$:
 *  $x_n + y_n \sqrt D = (x_1 + y_1 \sqrt D)^n$, i.e.
 *  $x_{n+1} = x_1 x_n + D y_1 y_n$, $y_{n+1} = x_1 y_n + y_1 x_n$.
 *  Answers grow fast: exact in \_\_int128 for all $D < 1021$ (first
 *  overflow, silent), else use BigInt or Python.
 * Usage: auto [x, y] = pell(61); // x = 1766319049, y = 226153980
 * Time: O(\text{period}) = O(\sqrt D \log D)
 * Status: stress-tested against brute force
 */
#pragma once

typedef __int128 lll;
pair<lll, lll> pell(ll D, int s = 1) {
	ll a0 = sqrtl(D), m = 0, d = 1;
	while (a0 * a0 > D) a0--;
	while ((a0 + 1) * (a0 + 1) <= D) a0++;
	ll a = a0;
	lll p0 = 1, p = a0, q0 = 0, q = 1;
	for (int k = 0;; k++) {
		m = d * a - m, d = (D - m * m) / d;
		a = (a0 + m) / d;
		if (d == 1) {
			if (k % 2 == (s == 1)) return {p, q};
			if (s < 0) return {0, 0};
		}
		lll t = a * p + p0; p0 = p, p = t;
		t = a * q + q0; q0 = q, q = t;
	}
}
