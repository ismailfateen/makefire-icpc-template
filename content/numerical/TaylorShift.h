/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (binomial expansion as one convolution)
 * Description: Given the coefficients of f (index i = coefficient of $x^i$,
 *  values in [0, mod), mod = 998244353), returns the coefficients of $f(x+c)$.
 *  Any ll c (negative ok). Requires $|f| \le$ mod.
 * Usage: vl g = taylorShift({0, 0, 1}, 3); // (x+3)^2 = {9, 6, 1}
 * Time: O(n \log n)
 * Status: stress-tested against brute force
 */
#pragma once

#include "NumberTheoreticTransform.h"

vl taylorShift(vl f, ll c) {
	int n = sz(f);
	if (!n) return {};
	c = (c % mod + mod) % mod;
	vl fa(n, 1), fi(n), b(n);
	rep(i,1,n) fa[i] = fa[i - 1] * i % mod;
	fi[n - 1] = modpow(fa[n - 1], mod - 2);
	for (int i = n - 1; i > 0; i--) fi[i - 1] = fi[i] * i % mod;
	ll p = 1;
	rep(i,0,n) {
		f[i] = f[i] * fa[i] % mod;
		b[n - 1 - i] = p * fi[i] % mod, p = p * c % mod;
	}
	f = conv(f, b);
	rep(i,0,n) f[i] = f[n - 1 + i] * fi[i] % mod;
	f.resize(n); return f;
}
