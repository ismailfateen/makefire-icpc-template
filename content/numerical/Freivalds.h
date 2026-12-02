/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Freivalds' algorithm
 * Description: Randomized check whether $AB = C$ modulo a prime p, for
 *  A $n \times m$, B $m \times k$, C $n \times k$ (nonempty, entries in [0, p),
 *  $p < 3 \cdot 10^9$). Never wrong when it returns false; a wrong C passes
 *  with probability $\le p^{-it}$. For integer matrices use a big p.
 * Usage: bool ok = freivalds(A, B, C, 1000000007);
 * Time: O(it \cdot (nm + mk + nk))
 * Status: stress-tested against brute force
 */
#pragma once

typedef vector<vector<ll>> Mat;
bool freivalds(const Mat& A, const Mat& B, const Mat& C, ll p,
		int it = 3) {
	static mt19937_64 gen(1234);
	auto mul = [&](const Mat& M, const vector<ll>& v) {
		vector<ll> r(sz(M));
		rep(i,0,sz(M)) rep(j,0,sz(v))
			r[i] = (r[i] + M[i][j] * v[j]) % p;
		return r;
	};
	while (it--) {
		vector<ll> v(sz(C[0]));
		for (ll& x : v) x = gen() % p;
		if (mul(A, mul(B, v)) != mul(C, v)) return 0;
	}
	return 1;
}
