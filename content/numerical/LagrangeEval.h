/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: Given y[i] = f(i) for i = 0..n-1 ($n \ge 1$) of a polynomial f
 *  with $\deg f < n$, returns f(x) modulo the global prime mod of ModPow.h
 *  (needs mod $\ge n$). $x \ge 0$ may be huge, $y_i \ge 0$. E.g.
 *  $\sum_{i=1}^x i^k$ is a polynomial of degree k+1 in x: feed k+2 values.
 * Usage: ll s = lagrange({0, 1, 5, 14}, 1000000); // sum of i^2 for i=1..x
 * Time: O(n)
 * Status: stress-tested
 */
#pragma once

#include "../number-theory/ModPow.h"

ll lagrange(vector<ll> y, ll x) {
	int n = sz(y); x %= mod;
	vector<ll> L(n + 1, 1), R = L, fi(n, 1);
	auto d = [&](int i) { return (x - i + mod) % mod; };
	rep(i,0,n) L[i + 1] = L[i] * d(i) % mod;
	for (int i = n; i--;) R[i] = R[i + 1] * d(i) % mod;
	ll f = 1, r = 0;
	rep(i,1,n) f = f * i % mod;
	fi[n - 1] = modpow(f, mod - 2);
	for (int i = n - 1; i > 0; i--) fi[i - 1] = fi[i] * i % mod;
	rep(i,0,n) {
		ll t = y[i] % mod * L[i] % mod * R[i + 1] % mod
			* fi[i] % mod * fi[n - 1 - i] % mod;
		r = (r + ((n - 1 - i) & 1 ? mod - t : t)) % mod;
	}
	return r;
}
