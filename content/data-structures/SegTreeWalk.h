/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Point-assign max segment tree, 0-indexed, with descent:
 *  first(a, v) = smallest $i \ge a$ with $val[i] \ge v$, or -1 if none.
 *  For "last $i \le b$" mirror it (check $l > b$, try the right child first).
 *  To find the first prefix sum reaching k (non-negative values): store sums,
 *  and at a node go left if t[2x] $\ge$ k, else k -= t[2x] and go right.
 *  \textbf{Use for} ``binary search on a segment tree'': first index at or after a with
 *  value $\ge$ v, with updates. Generic version (any monoid, lazy tags): maxRight in
 *  LazySegGen.h.
 * Usage: SegWalk st(n); st.update(i, v); int i = st.first(a, v);
 * Time: O(\log N) per operation
 * Status: stress-tested vs linear scan (5e3 runs, unset cells, none found); n=1e6, 1e6
 *  updates + walks in 0.26s
 */
#pragma once

struct SegWalk {
	int n; vector<ll> t;
	SegWalk(int n) : n(n), t(4 * n, LLONG_MIN) {}
	void update(int p, ll v, int x = 1, int l = 0, int r = -1) {
		if (r < 0) r = n - 1;
		if (l == r) { t[x] = v; return; }
		int m = (l + r) / 2;
		if (p <= m) update(p, v, 2*x, l, m);
		else update(p, v, 2*x+1, m+1, r);
		t[x] = max(t[2*x], t[2*x+1]);
	}
	int first(int a, ll v, int x = 1, int l = 0, int r = -1) {
		if (r < 0) r = n - 1;
		if (r < a || t[x] < v) return -1;
		if (l == r) return l;
		int m = (l + r) / 2, res = first(a, v, 2*x, l, m);
		return res != -1 ? res : first(a, v, 2*x+1, m+1, r);
	}
};
