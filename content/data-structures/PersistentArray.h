/**
 * Author: Make Fire
 * Date: 2026-12-09
 * License: CC0
 * Source: folklore (path copying on a balanced tree)
 * Description: Fully persistent array a[0..n-1] ($n \ge 1$), 0-indexed. Nodes live in
 *  arrays, children are int indices. The constructor builds version root0 from v.
 *  get(t, i) = a[i] in version t. set(t, i, x) returns a new version equal to t with
 *  a[i] = x; t itself is unchanged and can still be read or branched from.
 *  \textbf{Use for} ``go back to / branch from version k'' problems on arrays, and as the
 *  base of other persistent structures (stacks, queues, union-find by rank: see
 *  PersistentDSU.h). For range sums / k-th per version use PersistentSegTree.h.
 *  To adapt: T can be anything copyable; inner nodes store T() (unused).
 * Usage: PArr<int> p(v); vi ver{p.root0};
 *  ver.push_back(p.set(ver[k], i, x)); int y = p.get(ver[j], i);
 * Time: O(\log N) per get / set, O(N) build
 * Memory: 2N nodes + $\lceil \log_2 N \rceil + 1$ per set
 * Status: stress-tested vs copying the whole array per version (6e3 runs, n=1..20,
 *  random branching from any old version); n=q=1e6 in 0.7s
 */
#pragma once

template<class T> struct PArr {
	int n, root0; vi L, R; vector<T> V;
	PArr(const vector<T>& v) : n(sz(v)) { root0 = build(v, 0, n); }
	int nw(int l, int r, T x) {
		L.push_back(l); R.push_back(r); V.push_back(x); return sz(V) - 1;
	}
	int build(const vector<T>& v, int lo, int hi) {
		if (hi - lo == 1) return nw(0, 0, v[lo]);
		int m = (lo + hi) / 2, a = build(v, lo, m), b = build(v, m, hi);
		return nw(a, b, T());
	}
	T get(int t, int i) {
		for (int lo = 0, hi = n; hi - lo > 1;) {
			int m = (lo + hi) / 2;
			if (i < m) t = L[t], hi = m; else t = R[t], lo = m;
		}
		return V[t];
	}
	int set(int t, int i, T x, int lo = 0, int hi = -1) {
		if (hi < 0) hi = n;
		if (hi - lo == 1) return nw(0, 0, x);
		int m = (lo + hi) / 2, a = L[t], b = R[t];
		if (i < m) a = set(a, i, x, lo, m); else b = set(b, i, x, m, hi);
		return nw(a, b, T());
	}
};
