/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Bannai et al., The Runs Theorem (Lyndon roots)
 * Description: Finds all runs (maximal repetitions) of s: triples \{l, r, p\}
 *  such that s[l, r) has smallest period p, $r-l \ge 2p$, and the period
 *  cannot be extended to s[l-1] or s[r]. There are fewer than n runs and
 *  the sum of exponents (r-l)/p is below 3n. Sorted by (l, r).
 *  All squares/tandem repeats are substrings of runs.
 *  Uses hashing for LCP; swap in a suffix array + RMQ for determinism.
 * Usage: for (auto [l, r, p] : runs(s)) ...
 * Time: O(n \log n)
 * Status: stress-tested against brute force
 */
#pragma once

#include "Hashing.h"

vector<array<int, 3>> runs(string s) {
	int n = sz(s);
	string t(s.rbegin(), s.rend());
	HashInterval hs(s), ht(t);
	auto ext = [&](HashInterval& h, int i, int j) {
		int lo = 0, hi = n - max(i, j);
		while (lo < hi) {
			int m = (lo + hi + 1) / 2;
			if (h.hashInterval(i, i+m) == h.hashInterval(j, j+m))
				lo = m;
			else hi = m - 1;
		}
		return lo;
	};
	vector<array<int, 3>> res;
	rep(o,0,2) {
		vi st;
		for (int i = n; i--;) {
			while (sz(st)) {
				int j = st.back(), l = ext(hs, i, j);
				if (j + l == n || (s[i+l] < s[j+l]) == o) break;
				st.pop_back();
			}
			int j = st.empty() ? n : st.back();
			st.push_back(i);
			int L = i - ext(ht, n - i, n - j), R = j + ext(hs, i, j);
			if (R - L >= 2 * (j - i)) res.push_back({L, R, j - i});
		}
	}
	sort(all(res));
	res.erase(unique(all(res)), res.end());
	return res;
}
