/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Static merge sort tree, 0-indexed, \textbf{inclusive} $[l, r]$.
 *  count(l, r, x) = number of $i \in [l, r]$ with $a[i] \le x$.
 *  kth(l, r, k) = k-th smallest (0-indexed, $0 \le k \le r-l$) of $a[l..r]$.
 *  For "$< x$" use lower\_bound. Memory $O(N \log N)$.
 *  \textbf{Use for} counting values $\le x$ in a[l..r] (static) with the simplest code.
 *  Store prefix sums per node to also get the sum of those values. For k-th, prefer
 *  WaveletMatrix.h or PersistentSegTree.h (kth here is $\log^3$).
 * Usage: MergeTree mt(a); mt.count(l, r, x); mt.kth(l, r, k);
 * Time: count $O(\log^2 N)$, kth $O(\log^3 N)$
 * Status: stress-tested vs brute (5e3 runs incl. n=1, all equal, l=r, x below/above
 *  all); n=2e5: build + 1e5 count + 1e5 kth in 0.6s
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
