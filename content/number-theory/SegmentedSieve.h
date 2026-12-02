/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: All primes in $[L, R]$ (inclusive), for $R \le 10^{14}$ or
 *  so and $R - L \le 10^7$. Crosses out multiples of the primes $\le \sqrt R$.
 * Usage: vector<ll> ps = primesIn(1e12, 1e12 + 1e6);
 * Time: O((R - L) \log \log R + \sqrt R \log \log R)
 * Status: stress-tested against brute force
 */
#pragma once

vector<ll> primesIn(ll L, ll R) {
	L = max(L, 2LL);
	ll s = sqrtl(max(R, 0LL)) + 2;
	vector<char> c(max(R - L + 1, 0LL)), sm(s + 1);
	for (ll i = 2; i <= s; i++) if (!sm[i]) {
		for (ll j = i * i; j <= s; j += i) sm[j] = 1;
		for (ll j = max(i * i, (L + i - 1) / i * i); j <= R; j += i)
			c[j - L] = 1;
	}
	vector<ll> r;
	for (ll x = L; x <= R; x++) if (!c[x - L]) r.push_back(x);
	return r;
}
