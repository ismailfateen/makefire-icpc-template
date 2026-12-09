/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (lazy tag = composition of affine maps)
 * Description: Lazy segment tree mod any M, $2 \le M < 2^{31}$,
 *  0-indexed, \textbf{inclusive} $[l, r]$. Built from v (n = sz(v)
 *  $\ge 1$, entries in $[0, M)$). upd(l, r, a, b) sets
 *  $x_i \gets a x_i + b$ (mod M) for $l \le i \le r$, $a, b \in [0, M)$;
 *  so range assign c is (0, c), range multiply c is (c, 0), range
 *  add c is (1, c). query(l, r) = $\sum_{i=l}^{r} x_i$ mod M
 *  (in $[0, M)$, 0 if $l > r$).
 *  Tag (A, B) of a node means "children still need $x \gets Ax + B$".
 *  \textbf{Use for} ``range affine range sum'': range assign, multiply and add mod p
 *  mixed, with range sum.
 * Usage: LazyAffine st(v, 998244353); st.upd(l, r, a, b);
 *  ll s = st.query(l, r);
 * Time: O(\log N) per operation, O(N) build
 * Status: stress-tested vs naive array (2e4 random runs, n = 1..40,
 *  M in \{2, 3, 7, 998244353, $2^{31}-1$\}, a = 0 / 1 / b = 0 cases);
 *  n = q = 5e5 (build + ops) in 0.5s
 */
#pragma once

struct LazyAffine {
	int n; ll M; vector<ll> s, A, B;
	LazyAffine(const vector<ll>& v, ll M) : n(sz(v)), M(M),
			s(4*n), A(4*n, 1), B(4*n) { build(v, 1, 0, n-1); }
	void build(const vector<ll>& v, int x, int l, int r) {
		if (l == r) { s[x] = v[l]; return; }
		int m = (l + r) / 2;
		build(v, 2*x, l, m), build(v, 2*x+1, m+1, r);
		s[x] = (s[2*x] + s[2*x+1]) % M;
	}
	void app(int x, ll len, ll a, ll b) {
		s[x] = (a * s[x] + b * len) % M;
		A[x] = A[x] * a % M, B[x] = (B[x] * a + b) % M;
	}
	void push(int x, int l, int r) {
		int m = (l + r) / 2;
		app(2*x, m-l+1, A[x], B[x]), app(2*x+1, r-m, A[x], B[x]);
		A[x] = 1, B[x] = 0;
	}
	void upd(int L, int R, ll a, ll b, int x = 1, int l = 0,
			int r = -2) {
		if (r == -2) r = n - 1;
		if (R < l || r < L) return;
		if (L <= l && r <= R) return app(x, r-l+1, a, b);
		push(x, l, r); int m = (l + r) / 2;
		upd(L, R, a, b, 2*x, l, m), upd(L, R, a, b, 2*x+1, m+1, r);
		s[x] = (s[2*x] + s[2*x+1]) % M;
	}
	ll query(int L, int R, int x = 1, int l = 0, int r = -2) {
		if (r == -2) r = n - 1;
		if (R < l || r < L) return 0;
		if (L <= l && r <= R) return s[x];
		push(x, l, r); int m = (l + r) / 2;
		return (query(L, R, 2*x, l, m) +
			query(L, R, 2*x+1, m+1, r)) % M;
	}
};
