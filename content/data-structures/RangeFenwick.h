/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (two Fenwick trees)
 * Description: Range add, range sum over a[0..n-1], 0-indexed, all zero
 *  initially. All intervals \textbf{half-open} $[l, r)$, $0 \le l \le r \le n$.
 *  add(l, r, x): a[i] += x for $l \le i < r$. sum(l, r) = a[l] + ... +
 *  a[r-1]. pre(k) = a[0] + ... + a[k-1]. Uses
 *  pre(k) = k * $\sum x$ - $\sum x \cdot p$ over suffix adds at $p < k$.
 *  \textbf{Use for} range add + range sum with the least code and best constant.
 * Usage: RangeFT f(n); f.add(l, r, 5); ll s = f.sum(l, r);
 *  // closed [l, r]: f.add(l, r + 1, x), f.sum(l, r + 1)
 * Time: $O(\log N)$ per operation
 * Status: stress-tested vs brute (2e4 cases, n<=1, negatives, empty
 *  ranges); 1e6 ops on n=1e6 in 0.2s
 */
#pragma once

struct RangeFT {
	int n; vector<ll> b, c;
	RangeFT(int n) : n(n), b(n + 1), c(n + 1) {}
	void suf(int p, ll x) { // a[i] += x for i >= p
		for (int j = p + 1; j <= n; j += j & -j)
			b[j] += x, c[j] += x * p;
	}
	void add(int l, int r, ll x) { suf(l, x), suf(r, -x); }
	ll pre(int k) {
		ll s = 0, t = 0;
		for (int j = k; j > 0; j &= j - 1) s += b[j], t += c[j];
		return k * s - t;
	}
	ll sum(int l, int r) { return pre(r) - pre(l); }
};
