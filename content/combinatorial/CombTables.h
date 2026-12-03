/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore, OEIS
 * Description: Tables mod md (all entries in [0, md), needs
 *  $2 \le$ md $\le 2^{31}$, any md unless noted). Triangles are
 *  t[i][k] for $0 \le k \le i \le n$ (row i has i+1 entries):
 *  stirling1: unsigned c(i,k) = \# perms of i with k cycles;
 *  stirling2: S(i,k) = \# partitions of i items into k sets;
 *  eulerian: E(i,k) = \# perms of i with k ascents (E(0,0)=1).
 *  Vectors v[0..n]: bell B(i) (= $\sum_k$ S(i,k)); partitions p(i)
 *  (pentagonal); distinctParts q(i) (= into odd parts);
 *  derange D(i) (D(0)=1); catalan C(i) (needs md prime $> n+1$).
 * Usage: auto S = stirling2(100, mod); S[5][2] == 15
 *  vl p = partitions(100000, mod);
 * Time: triangles and bell $O(n^2)$; partitions, distinctParts
 *  $O(n \sqrt n)$; derange, catalan O(n). Triangles use $n^2/2$ ll
 *  (n = 5000: 100MB each).
 * Status: all vs brute-force enumeration (n <= 10..45), vs OEIS values
 *  (A008275/7, A008292, A000110, A000041, A000009, A000166, A000108),
 *  and identities (row sums, Touchard, O(n^2) dp) for n <= 3000;
 *  partitions(1e5) 0.04s, (1e6) 1.3s; stirling1+2(5000) 0.15s
 */
#pragma once

typedef vector<ll> vl;
typedef vector<vl> vvl;
// t[i][k] = a t[i-1][k-1] + b t[i-1][k] with (a, b) = f(i, k)
template<class F> vvl combTri(int n, ll md, F f) {
	vvl t(n + 1); t[0] = {1 % md};
	rep(i,1,n+1) {
		t[i].assign(i + 1, 0);
		rep(k,0,i+1) {
			auto [a, b] = f(i, k);
			if (k) t[i][k] = a * t[i-1][k-1];
			if (k < i) t[i][k] += b * t[i-1][k];
			t[i][k] %= md;
		}
	}
	return t;
}
typedef pair<ll, ll> pll;
vvl stirling1(int n, ll md) {
	return combTri(n, md, [](ll i, ll) { return pll(1, i - 1); });
}
vvl stirling2(int n, ll md) {
	return combTri(n, md, [](ll, ll k) { return pll(1, k); });
}
vvl eulerian(int n, ll md) {
	return combTri(n, md,
		[](ll i, ll k) { return pll(i - k, k + 1); });
}
vl bell(int n, ll md) { // Bell triangle
	vl B(n + 1), r{1 % md};
	rep(i,0,n+1) {
		B[i] = r[0];
		vl s{r.back()};
		for (ll x : r) s.push_back((s.back() + x) % md);
		r.swap(s);
	}
	return B;
}
vl partitions(int n, ll md) {
	vl p(n + 1); p[0] = 1 % md;
	rep(i,1,n+1) for (ll k = 1, g; (g = k * (3*k - 1) / 2) <= i; k++) {
		ll s = p[i-g] + (g + k <= i ? p[i-g-k] : 0);
		p[i] = (p[i] + (k & 1 ? s : 2 * md - s)) % md;
	}
	return p;
}
vl distinctParts(int n, ll md) {
	vl q(n + 1), d(n + 1), e; // d[i]: i into exactly k distinct
	q[0] = d[0] = 1 % md;
	for (int k = 1; k * (k + 1) / 2 <= n; k++) {
		e.assign(n + 1, 0);
		rep(i,k,n+1) e[i] = (e[i-k] + d[i-k]) % md;
		d.swap(e);
		rep(i,0,n+1) q[i] = (q[i] + d[i]) % md;
	}
	return q;
}
vl derange(int n, ll md) {
	vl D(n + 1); D[0] = 1 % md;
	rep(i,2,n+1) D[i] = (i - 1) * (D[i-1] + D[i-2]) % md;
	return D;
}
vl catalan(int n, ll md) {
	vl iv(n + 2, 1), C(n + 1); C[0] = 1 % md;
	rep(i,2,n+2) iv[i] = (md - md / i) * iv[md % i] % md;
	rep(i,0,n) C[i+1] = C[i] * (4 * i + 2) % md * iv[i+2] % md;
	return C;
}
