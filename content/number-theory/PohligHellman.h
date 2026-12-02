/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Wikipedia (Pohlig-Hellman algorithm)
 * Description: Discrete log modulo a prime $p < 2^{62}$: smallest $x \ge 0$
 *  with $g^x \equiv h \pmod p$, or $-1$. Requires $p \nmid g$. Fast when
 *  $p - 1$ is smooth: works in the subgroups of prime order $q \mid
 *  \text{ord}(g)$ with baby-step giant-step, digit by digit, then CRT.
 *  For general moduli or non-smooth $p - 1$ use ModLog.h.
 * Usage: ll x = discreteLog(3, 13, 1000000007);
 * Time: O(\text{factor}(p) + \sum_{q^e \| p-1} e (\sqrt q + \log p) \log p)
 * Status: stress-tested against brute force
 */
#pragma once

#include "Factor.h"
#include "euclid.h"

ll discreteLog(ull g, ull h, ull p) {
	g %= p, h %= p;
	auto f = factor(p - 1);
	sort(all(f)), f.erase(unique(all(f)), f.end());
	ull n = p - 1, x = 0, M = 1;
	for (ull q : f)
		while (n % q == 0 && modpow(g, n / q, p) == 1) n /= q;
	if (!h || modpow(h, n, p) != 1) return -1;
	for (ull q : f) if (n % q == 0) {
		ull G = modpow(g, n / q, p), s = sqrtl(q) + 1, c = 0,
			pe = 1, B = modpow(G, q - s % q, p), t, j;
		unordered_map<ull, ull> T;
		t = 1; rep(i,0,(int)s) T.emplace(t, i), t = modmul(t, G, p);
		for (; n / pe % q == 0; pe *= q) {
			t = modmul(h, modpow(g, n - c, p), p);
			t = modpow(t, n / pe / q, p);
			for (j = 0; !T.count(t); j += s) t = modmul(t, B, p);
			c += (j + T[t]) % q * pe;
		}
		ll u, v; euclid(M % pe, pe, u, v);
		u = modmul((c + pe - x % pe) % pe, (u % (ll)pe + pe) % pe, pe);
		x += M * u, M *= pe;
	}
	return x;
}
