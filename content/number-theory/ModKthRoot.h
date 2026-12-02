/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: Some $x$ with $x^k \equiv a \pmod p$, $p$ prime, or $-1$ if
 *  none. With $g$ a primitive root, solves $k y \equiv \log_g a \pmod{p-1}$.
 *  If $a \not\equiv 0$ there are $d = \gcd(k, p-1)$ roots: $x w^i$, $i < d$,
 *  with $w = g^{(p-1)/d}$. Solvable iff $a^{(p-1)/d} \equiv 1$.
 *  Speed as PohligHellman.h (smooth $p-1$, or $p \le 10^{12}$ or so).
 * Usage: ll x = kthRoot(4, 2, 7); // 2 or 5
 * Time: O(\text{discreteLog}(p))
 * Status: stress-tested against brute force
 */
#pragma once

#include "PohligHellman.h"
#include "PrimitiveRoot.h"

ll kthRoot(ull a, ull k, ull p) {
	a %= p;
	if (!k) return a == 1 ? 1 : -1;
	if (!a) return 0;
	ull g = primitiveRoot(p), n = p - 1, L = discreteLog(g, a, p);
	ull d = __gcd(k, n), m = n / d;
	if (L % d) return -1;
	ll u, v; euclid(k / d % m, m, u, v);
	u = modmul(L / d % m, (u % (ll)m + m) % m, m);
	return modpow(g, u, p);
}
