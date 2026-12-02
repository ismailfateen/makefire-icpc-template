/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: https://en.wikipedia.org/wiki/De_Bruijn_sequence
 * Description: Cyclic sequence of length $k^n$ over $\{0..k-1\}$ in which every
 *  length-n word appears exactly once. For a linear string append its first n-1
 *  symbols (CSES De Bruijn Sequence: k = 2).
 * Usage: vi s = deBruijn(2, 3); // 0 0 0 1 0 1 1 1
 * Time: O(k^n)
 * Status: stress-tested against brute force
 */
#pragma once

vi deBruijn(int k, int n) {
	vi a(n + 1), res;
	auto db = [&](auto& self, int t, int p) -> void {
		if (t > n) {
			if (n % p == 0) rep(i,1,p+1) res.push_back(a[i]);
			return;
		}
		a[t] = a[t - p]; self(self, t + 1, p);
		rep(j, a[t - p] + 1, k) a[t] = j, self(self, t + 1, t);
	};
	db(db, 1, 1);
	return res;
}
