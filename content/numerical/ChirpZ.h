/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Bluestein's trick, $ik = \binom{i+k}{2} - \binom{i}{2} - \binom{k}{2}$
 * Description: Evaluates f (coefficients, values in [0, mod), mod = 998244353)
 *  at the m points $a r^k$, $k = 0 \dots m-1$; returns the m values.
 *  Requires $r \not\equiv 0$; a may be 0. Points need not be distinct.
 * Usage: vl y = chirpZ({1, 1}, 2, 3, 3); // f=1+x at 2,6,18 = {3,7,19}
 * Time: O((n + m) \log (n + m))
 * Status: stress-tested against brute force
 */
#pragma once

#include "NumberTheoreticTransform.h"

vl chirpZ(const vl& f, ll a, ll r, int m) {
	int n = sz(f);
	if (!n) return vl(m);
	auto tri = [&](ll x, int k) { // tri[j] = x^(j choose 2)
		vl v(k, 1); ll s = 1;
		rep(j,1,k) v[j] = v[j - 1] * s % mod, s = s * x % mod;
		return v;
	};
	vl B = tri(r % mod, n + m - 1), A(n), res(m);
	vl I = tri(modpow(r % mod, mod - 2), max(n, m));
	ll p = 1; a %= mod;
	rep(i,0,n)
		A[n-1-i] = f[i] * p % mod * I[i] % mod, p = p * a % mod;
	B = conv(A, B);
	rep(k,0,m) res[k] = B[n - 1 + k] * I[k] % mod;
	return res;
}
