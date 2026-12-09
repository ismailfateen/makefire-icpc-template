/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (stack construction)
 * Description: Min-Cartesian tree of a (0-indexed): the root is the position of
 *  the minimum (leftmost one on ties), its left/right subtrees are the trees
 *  of the parts before/after it. Returns {par, lc, rc}, -1 = none; the root is
 *  the i with par[i] = -1. Subtree of i is a contiguous range of a.
 *  For a max-tree, use greater (or negate a).
 *  \textbf{Use for} ``split at the minimum'' problems: divide and conquer on the min,
 *  counting subarrays where a[i] is the min, building a treap in O(n). For just the
 *  spans use MonotonicStack.h.
 * Usage: auto [par, lc, rc] = cartesianTree(a);
 * Time: O(N)
 * Status: stress-tested against brute force
 */
#pragma once

template<class T> array<vi, 3> cartesianTree(const vector<T>& a) {
	int n = sz(a); vi p(n, -1), l(n, -1), r(n, -1), s;
	rep(i,0,n) {
		int last = -1;
		while (sz(s) && a[i] < a[s.back()])
			last = s.back(), s.pop_back();
		if (last >= 0) p[last] = i, l[i] = last;
		if (sz(s)) p[i] = s.back(), r[s.back()] = i;
		s.push_back(i);
	}
	return {p, l, r};
}
