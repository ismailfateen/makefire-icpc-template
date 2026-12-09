/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (GSS1/GSS3)
 * Description: Max subarray sum on a[0..n-1] with point assign. Node =
 *  (s = sum, p = best prefix, q = best suffix, b = best). query(l, r) on
 *  the \textbf{inclusive} range $[l, r]$, needs $l \le r$; its .b is the max
 *  sum of a \textbf{non-empty} subarray (all-negative gives the max
 *  element). To allow the empty subarray, make leaf(x) return
 *  \{x, max(x,0), max(x,0), max(x,0)\} and unit = \{0, 0, 0, 0\}.
 *  The unit uses -INF; needs |sums| well below $10^{18}$.
 *  \textbf{Use for} max subarray sum in a range with point updates (GSS). The (sum,
 *  prefix, suffix, best) node adapts to any ``best contiguous segment'' query.
 * Usage: MaxSub t(a); t.update(i, x); ll best = t.query(l, r).b;
 * Time: $O(N)$ build, $O(\log N)$ per operation
 * Status: stress-tested vs Kadane (all-negative, n=1, ties)
 *  and O(n^2) brute, also s/p/q; n=q=2e5 in 0.03s
 */
#pragma once

struct MaxSub {
	static constexpr ll INF = LLONG_MAX / 4;
	struct N { ll s, p, q, b; };
	static constexpr N unit{0, -INF, -INF, -INF};
	static N leaf(ll x) { return {x, x, x, x}; }
	static N f(N a, N c) {
		return {a.s + c.s, max(a.p, a.s + c.p), max(c.q, c.s + a.q),
			max({a.b, c.b, a.q + c.p})};
	}
	vector<N> s; int n;
	MaxSub(const vector<ll>& a) : s(2 * sz(a)), n(sz(a)) {
		rep(i,0,n) s[i + n] = leaf(a[i]);
		for (int i = n; --i > 0;) s[i] = f(s[2*i], s[2*i + 1]);
	}
	void update(int pos, ll val) {
		for (s[pos += n] = leaf(val); pos /= 2;)
			s[pos] = f(s[pos * 2], s[pos * 2 + 1]);
	}
	N query(int b, int e) { // [b, e]
		N ra = unit, rb = unit;
		for (b += n, e += n + 1; b < e; b /= 2, e /= 2) {
			if (b % 2) ra = f(ra, s[b++]);
			if (e % 2) rb = f(s[--e], rb);
		}
		return f(ra, rb);
	}
};
