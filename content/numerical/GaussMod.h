/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Solves $Ax = b$ modulo a prime $p < 3 \cdot 10^9$, $A$ is $n \times m$ ($n, m \ge 1$).
 *  Returns -1 if there is no solution, else the rank $r$; then there are exactly
 *  $p^{m-r}$ solutions and $x$ is one of them (free variables set to 0).
 *  Takes A, b by value; entries may be any ll (reduced mod p first).
 *  The rank of $A$ alone: call with $b = 0$.
 * Usage: vector<ll> x; int r = gaussMod(A, b, x, p);
 * Time: O(n m \min(n, m))
 * Status: stress-tested against brute force
 */
#pragma once

ll mpow(ll b, ll e, ll p) {
	ll r = 1;
	for (b %= p; e; e >>= 1, b = b * b % p) if (e & 1) r = r * b % p;
	return r;
}
int gaussMod(vector<vector<ll>> A, vector<ll> b, vector<ll>& x, ll p) {
	int n = sz(A), m = sz(A[0]), r = 0; vi piv;
	rep(i,0,n) {
		A[i].push_back(b[i]);
		for (ll& v : A[i]) v = (v % p + p) % p;
	}
	rep(c,0,m) {
		int s = r;
		while (s < n && !A[s][c]) s++;
		if (s == n) continue;
		swap(A[r], A[s]);
		ll iv = mpow(A[r][c], p - 2, p);
		for (ll& v : A[r]) v = v * iv % p;
		rep(i,0,n) if (i != r && A[i][c]) {
			ll f = A[i][c];
			rep(j,c,m+1) A[i][j] = (A[i][j] + (p - f) * A[r][j]) % p;
		}
		piv.push_back(c);
		if (++r == n) break;
	}
	rep(i,r,n) if (A[i][m]) return -1;
	x.assign(m, 0);
	rep(i,0,r) x[piv[i]] = A[i][m];
	return r;
}
