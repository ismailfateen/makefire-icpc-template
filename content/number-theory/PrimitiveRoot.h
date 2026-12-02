/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: Smallest primitive root g modulo a prime p: the powers of g
 *  hit every nonzero residue. g is one iff $g^{(p-1)/q} \neq 1$ for all primes
 *  $q \mid p-1$. For a non-prime modulus (1, 2, 4, $p^k$, $2p^k$ only) replace
 *  p - 1 by $\phi(m)$ and skip g with $\gcd(g, m) > 1$.
 * Usage: ull g = primitiveRoot(998244353); // 3
 * Time: O(\text{factor}(p) + g \log^2 p), $g$ is tiny in practice
 * Status: stress-tested
 */
#pragma once

#include "Factor.h"

ull primitiveRoot(ull p) {
	auto f = factor(p - 1);
	sort(all(f)), f.erase(unique(all(f)), f.end());
	for (ull g = 1;; g++) {
		bool ok = 1;
		for (ull q : f) ok &= modpow(g, (p - 1) / q, p) != 1;
		if (ok) return g;
	}
}
