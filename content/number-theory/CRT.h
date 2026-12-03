/**
 * Author: Simon Lindholm
 * Date: 2019-05-22
 * License: CC0
 * Description: Chinese Remainder Theorem.
 *  \texttt{crt(a, m, b, n)} computes $x$ such that $x\equiv a \pmod m$, $x\equiv b \pmod n$.
 *  m, n need not be coprime; asserts if there is no solution
 *  ($a \not\equiv b \pmod{\gcd(m, n)}$).
 *  If $|a| < m$ and $|b| < n$, $x$ will obey $0 \le x < \text{lcm}(m, n)$.
 *  Assumes $mn < 2^{62}$. More equations: x = crt(x, M, c, k), M = lcm(M, k).
 * Usage: ll x = crt(2, 3, 3, 5); // 8
 * Time: $\log(n)$
 * Status: exhaustive vs brute for m, n $\le$ 40, all $|a| < m$, $|b| < n$
 *  (incl. no-solution), 1.2e7 random up to $mn < 2^{62}$ (also
 *  non-coprime); 1e7 calls 0.2 s
 */
#pragma once

#include "euclid.h"

ll crt(ll a, ll m, ll b, ll n) {
	if (n > m) swap(a, b), swap(m, n);
	ll x, y, g = euclid(m, n, x, y);
	assert((a - b) % g == 0); // else no solution
	x = (b - a) % n * x % n / g * m + a;
	return x < 0 ? x + m*n/g : x;
}
