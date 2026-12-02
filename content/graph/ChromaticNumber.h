/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Bjorklund, Husfeldt, Koivisto (inclusion-exclusion)
 * Description: Chromatic number of a graph with $n \le 23$ nodes, given as
 *  adjacency bitmasks (adj[v] bit u set iff edge u-v, no self loops).
 *  ind[S] = number of independent subsets of S; the graph is k-colorable
 *  iff $\sum_S (-1)^{n-|S|} ind[S]^k \ne 0$, computed mod a prime (wrong
 *  only if the true count is divisible by it; very unlikely).
 * Usage: int k = chromaticNumber(adj);
 * Time: O(2^n n), memory $8 \cdot 2^n$ bytes
 * Status: stress-tested against brute force
 */
#pragma once

int chromaticNumber(vi& adj) {
	int n = sz(adj), N = 1 << n;
	const ll md = 1e9 + 7;
	vi ind(N), p(N, 1);
	ind[0] = 1;
	rep(S,1,N) {
		int v = __builtin_ctz(S), R = S ^ 1 << v;
		ind[S] = ind[R] + ind[R & ~adj[v]];
	}
	rep(k,1,n + 1) {
		ll s = 0;
		rep(S,0,N) {
			p[S] = (int)((ll)p[S] * ind[S] % md);
			s += (n - __builtin_popcount(S)) & 1 ? md - p[S] : p[S];
		}
		if (s % md) return k;
	}
	return n;
}
