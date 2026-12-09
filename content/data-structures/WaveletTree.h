/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore (CSES Range Queries and Copies style counting)
 * Description: Static range queries on values: k-th smallest and count of values
 *  $\le$ k in a half-open range [L, R) (0-indexed). Values can be any ints,
 *  v must be non-empty. kth uses 1-indexed k, $1 \le k \le R - L$.
 *  \textbf{Use for} same queries as WaveletMatrix.h with simpler code, int values only,
 *  slower build.
 * Usage: Wavelet w(v); w.kth(L, R, 1) is the min of v[L..R).
 *  Count in [c, d]: w.leq(L, R, d) - w.leq(L, R, c - 1)
 * Time: $O(\log V)$ per query, $O(n \log V)$ build
 * Status: stress-tested vs sorting brute (5e3 runs incl. values $\pm$INT\_MAX, all
 *  equal, n=1); n=2e5: build + 2e5 kth + 2e5 leq in 1.0s
 */
#pragma once

struct Wavelet {
	int lo, hi; Wavelet *l = 0, *r = 0; vi b; // b[i] = # of first i going left
	Wavelet(vi v) : Wavelet(all(v), *min_element(all(v)), *max_element(all(v))) {}
	Wavelet(vi::iterator f, vi::iterator t, int x, int y) : lo(x), hi(y) {
		if (lo == hi || f >= t) return;
		int m = int(((ll)lo + hi) >> 1);
		auto le = [m](int z) { return z <= m; };
		b = {0};
		for (auto it = f; it != t; it++) b.push_back(b.back() + le(*it));
		auto p = stable_partition(f, t, le);
		l = new Wavelet(f, p, lo, m); r = new Wavelet(p, t, m + 1, hi);
	}
	int kth(int L, int R, int k) { // 1-indexed k, needs k <= R - L
		if (lo == hi) return lo;
		int c = b[R] - b[L];
		if (k <= c) return l->kth(b[L], b[R], k);
		return r->kth(L - b[L], R - b[R], k - c);
	}
	int leq(int L, int R, int k) {
		if (L >= R || k < lo) return 0;
		if (hi <= k) return R - L;
		return l->leq(b[L], b[R], k) + r->leq(L - b[L], R - b[R], k);
	}
};
