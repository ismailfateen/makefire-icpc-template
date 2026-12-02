/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Static merge sort tree, 0-indexed, \textbf{inclusive} $[l, r]$.
 *  count(l, r, x) = number of $i \in [l, r]$ with $a[i] \le x$.
 *  kth(l, r, k) = k-th smallest (0-indexed, $0 \le k \le r-l$) of $a[l..r]$.
 *  For "$< x$" use lower\_bound. Memory $O(N \log N)$.
 * Usage: MergeTree mt(a); mt.count(l, r, x); mt.kth(l, r, k);
 * Time: count $O(\log^2 N)$, kth $O(\log^3 N)$
 * Status: stress-tested against brute force
 */
#pragma once

struct MergeTree {
	int n; vector<vi> t;
	MergeTree(const vi& a) : n(sz(a)), t(2 * n) {
		rep(i,0,n) t[i + n] = {a[i]};
		for (int i = n - 1; i > 0; i--)
			merge(all(t[2*i]), all(t[2*i+1]), back_inserter(t[i]));
	}
	int count(int l, int r, int x) {
		int res = 0;
		auto f = [&](vi& v) { return int(upper_bound(all(v), x) - v.begin()); };
		for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
			if (l % 2) res += f(t[l++]);
			if (r % 2) res += f(t[--r]);
		}
		return res;
	}
	int kth(int l, int r, int k) {
		vi& s = t[1]; // all values, sorted
		int lo = 0, hi = n - 1;
		while (lo < hi) {
			int m = (lo + hi) / 2;
			if (count(l, r, s[m]) > k) hi = m; else lo = m + 1;
		}
		return s[lo];
	}
};
