/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (lazy tag = first term + difference)
 * Description: Lazy segment tree over n $\ge 1$ values (initially 0),
 *  0-indexed, \textbf{inclusive} $[l, r]$, no modulus (ll).
 *  add(l, r, a, d): $x_i$ += $a + (i - l) d$ for $l \le i \le r$
 *  (arithmetic progression; d = 0 is plain range add; for
 *  "$x_i$ += $c + i d$" pass a = c + l*d).
 *  query(l, r) = $\sum_{i=l}^{r} x_i$ (0 if $l > r$).
 *  Sums of APs are APs, so tag (A, D) = "add A + D(i - left end)".
 *  For a mod version reduce every product (len(len-1)/2 is exact).
 *  \textbf{Use for} adding 1, 2, 3, ... (staircase / arithmetic progression) over a
 *  range, with range sums.
 * Usage: RangeAP st(n); st.add(l, r, 1, 1); // +1, +2, +3, ...
 *  ll s = st.query(l, r);
 * Time: O(\log N) per operation
 * Status: stress-tested vs naive array (2e4 random runs, n = 1..40,
 *  d = 0, negative a and d, single cells); n = q = 5e5 in 0.3s
 */
#pragma once

struct RangeAP {
	int n; vector<ll> s, A, D;
	RangeAP(int n) : n(n), s(4*n), A(4*n), D(4*n) {}
	void app(int x, int l, int r, ll a, ll d) {
		ll len = r - l + 1;
		s[x] += a * len + d * (len * (len - 1) / 2);
		A[x] += a, D[x] += d;
	}
	void push(int x, int l, int r) {
		int m = (l + r) / 2;
		app(2*x, l, m, A[x], D[x]);
		app(2*x+1, m+1, r, A[x] + D[x] * (m + 1 - l), D[x]);
		A[x] = D[x] = 0;
	}
	void add(int L, int R, ll a, ll d, int x = 1, int l = 0,
			int r = -2) {
		if (r == -2) r = n - 1;
		if (R < l || r < L) return;
		if (L <= l && r <= R) return app(x, l, r, a + d * (l - L), d);
		push(x, l, r); int m = (l + r) / 2;
		add(L, R, a, d, 2*x, l, m), add(L, R, a, d, 2*x+1, m+1, r);
		s[x] = s[2*x] + s[2*x+1];
	}
	ll query(int L, int R, int x = 1, int l = 0, int r = -2) {
		if (r == -2) r = n - 1;
		if (R < l || r < L) return 0;
		if (L <= l && r <= R) return s[x];
		push(x, l, r); int m = (l + r) / 2;
		return query(L, R, 2*x, l, m) + query(L, R, 2*x+1, m+1, r);
	}
};
