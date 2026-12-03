/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: multOrder(a, m) = smallest $k \ge 1$ with
 *  $a^k \equiv 1 \pmod m$; needs $\gcd(a, m) = 1$, $1 \le m \le 7 \cdot
 *  10^{18}$ (m = 1 gives 1). $a^x \equiv 1$ iff ord $\mid x$.
 *  carmichael(m) = $\lambda(m)$ = max order = lcm of $\lambda(p^k)$,
 *  $\lambda(p^k) = \phi(p^k)$ except $\lambda(2^k) = 2^{k-2}$ for
 *  $k \ge 3$; ord $\mid \lambda(m) \mid \phi(m)$. A primitive root
 *  exists iff $\lambda(m) = \phi(m)$.
 * Usage: ull o = multOrder(2, 1000000007); // 500000003
 * Time: two factorizations, $O(m^{1/4} + \log^2 m)$
 * Status: stress-tested vs brute for all m <= 2000, all coprime a
 *  (order and $\lambda$); 6k random m <= 1e18 checked via $a^o = 1$,
 *  $a^{o/p} 
e 1$ (128-bit pow); 1000 semiprimes ~1e18 in 0.5s
 */
#pragma once

#include "Factor.h"

ull carmichael(ull m) {
	auto f = factor(m); sort(all(f));
	ull r = 1;
	for (int i = 0, j; i < sz(f); i = j) {
		ull p = f[i], l = p - 1;
		for (j = i + 1; j < sz(f) && f[j] == p; j++) l *= p;
		if (p == 2 && j - i > 2) l /= 2;
		r = r / __gcd(r, l) * l;
	}
	return r;
}
ull multOrder(ull a, ull m) {
	ull o = carmichael(m);
	for (ull q : factor(o))
		if (modpow(a % m, o / q, m) == 1) o /= q;
	return o;
}
