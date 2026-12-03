/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (Minkowski sum; monotone argmin by D\&C)
 * Description: Min-plus convolution $c_k = \min_{i+j=k} a_i + b_j$,
 *  returns c of size n + m - 1 (a, b nonempty, 0-indexed).
 *  minPlusCC: a and b both convex ($a_{i+1} - a_i$ nondecreasing);
 *  merges the difference sequences, c is convex too.
 *  minPlusAC: a arbitrary, b convex (uses that the leftmost
 *  optimal i is nondecreasing in k). Use INF $\approx 10^{18}/4$ for
 *  missing entries of a only. For max-plus with concave sequences
 *  negate everything.
 * Usage: vector<ll> c = minPlusAC(a, b); // b convex
 * Time: minPlusCC O(n + m), minPlusAC $O((n + m) \log (n + m))$
 * Status: vs O(nm) brute on random convex / arbitrary inputs
 *  (sizes 1..60, ties, linear, constant, |values| up to 1e15);
 *  CC n = m = 1e6 0.01s, AC n = m = 2e5 0.005s
 */
#pragma once

typedef vector<ll> vl;
vl minPlusCC(const vl& a, const vl& b) {
	int n = sz(a), m = sz(b), i = 0, j = 0;
	vl c(n + m - 1);
	c[0] = a[0] + b[0];
	rep(k,1,n+m-1) {
		if (j == m - 1 || (i < n - 1 &&
				a[i+1] - a[i] < b[j+1] - b[j])) i++;
		else j++;
		c[k] = a[i] + b[j];
	}
	return c;
}
vl minPlusAC(const vl& a, const vl& b) {
	int n = sz(a), m = sz(b);
	vl c(n + m - 1);
	auto go = [&](int l, int r, int il, int ir, auto& self) -> void {
		if (l >= r) return;
		int k = (l + r) / 2, best = -1;
		for (int i = max(il, k - m + 1); i <= min(ir, k); i++)
			if (best < 0 || a[i] + b[k-i] < c[k])
				c[k] = a[i] + b[k-i], best = i;
		self(l, k, il, best, self), self(k + 1, r, best, ir, self);
	};
	go(0, n + m - 1, 0, n - 1, go);
	return c;
}
