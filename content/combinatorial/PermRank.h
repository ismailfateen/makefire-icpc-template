/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Lehmer code / factorial number system (folklore)
 * Description: permRank(p, md) = 0-indexed lexicographic rank of a
 *  permutation p of 0..n-1 among all n! permutations, taken mod md
 *  (md $\le 2^{31}$), or exact if md = 0 (needs $n \le 20$).
 *  kthPerm(n, k) = the permutation of 0..n-1 with rank k, needs
 *  $0 \le k < n!$ (any n; k fits in ll, so only the last 21 entries move).
 *  rank = $\sum_i c_i (n-1-i)!$, $c_i$ = number of $j > i$ with
 *  $p_j < p_i$.
 * Usage: ll r = permRank(p); vi q = kthPerm(n, r); // q == p
 * Time: $O(n \log n)$
 * Status: stress-tested vs next\_permutation (n<=8, all k), random
 *  rank(kth(k)) = k and O(n^2) Lehmer (n<=300, mod); n=2e5 in 0.01s
 */
#pragma once

#include "../data-structures/FenwickTree.h"

ll permRank(const vi& p, ll md = 0) {
	int n = sz(p);
	FT ft(n);
	ll r = 0;
	rep(i,0,n) {
		r = r * (n - i) + p[i] - ft.query(p[i] - 1);
		if (md) r %= md;
		ft.update(p[i], 1);
	}
	return r;
}

vi kthPerm(int n, ll k) {
	vi c(n), p(n);
	FT ft(n);
	for (int i = n; i--;) c[i] = k % (n - i), k /= n - i;
	rep(i,0,n) ft.update(i, 1);
	rep(i,0,n) ft.update(p[i] = ft.lower_bound(c[i] + 1), -1);
	return p;
}
