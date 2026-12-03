/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (Hessenberg reduction + La Budde recurrence)
 * Description: Characteristic polynomial $p(x) = \det(xI - A)$ of an
 *  n x n matrix mod a prime md $< 2^{31}$, entries in [0, md).
 *  Returns p[0..n] (p[i] = coeff. of $x^i$, p[n] = 1; n = 0 gives
 *  \{1\}). $\det A = (-1)^n p[0]$, trace $= -p[n-1]$, $p(A) = 0$.
 *  A is reduced to upper Hessenberg form H by similarity, then
 *  $p_{k+1} = (x - H_{kk}) p_k - \sum_{i<k} H_{ik}
 *  \prod_{l=i+1}^{k} H_{l,l-1} \, p_i$.
 * Usage: vector<ll> p = charPoly(A, 998244353);
 * Time: O(n^3)
 * Status: vs Leibniz expansion of det(xI - A) with polynomial
 *  entries (n <= 6, md = 2, 3, 5, 7, 998244353, 1e9+7) and vs
 *  det(cI - A) at random c (n <= 30); det, trace, Cayley-Hamilton
 *  (also md = 2^31-1); zero, n = 0/1, singular, nilpotent, diagonal,
 *  already Hessenberg, similarity invariance; n = 500 in 0.23s
 */
#pragma once

vector<ll> charPoly(vector<vector<ll>> a, ll md) {
	int n = sz(a);
	auto inv = [&](ll b) {
		ll r = 1;
		for (ll e = md - 2; e; e /= 2, b = b * b % md)
			if (e & 1) r = r * b % md;
		return r;
	};
	rep(j,0,n-2) {
		int r = j + 1;
		while (r < n && !a[r][j]) r++;
		if (r == n) continue;
		swap(a[r], a[j+1]);
		rep(i,0,n) swap(a[i][r], a[i][j+1]);
		ll v = inv(a[j+1][j]);
		rep(i,j+2,n) if (a[i][j]) {
			ll c = a[i][j] * v % md;
			rep(k,0,n) a[i][k] = (a[i][k] + (md - c) * a[j+1][k]) % md;
			rep(k,0,n) a[k][j+1] = (a[k][j+1] + c * a[k][i]) % md;
		}
	}
	vector<vector<ll>> p(n + 1, vector<ll>(n + 1));
	p[0][0] = 1;
	rep(k,0,n) {
		rep(i,0,k+1) p[k+1][i+1] = p[k][i];
		rep(i,0,k+1) p[k+1][i] = (p[k+1][i] +
			(md - a[k][k]) * p[k][i]) % md;
		ll t = 1;
		for (int i = k; i--;) {
			t = t * a[i+1][i] % md;
			ll c = (md - t * a[i][k] % md) % md;
			rep(l,0,i+1) p[k+1][l] = (p[k+1][l] + c * p[i][l]) % md;
		}
	}
	return p[n];
}
