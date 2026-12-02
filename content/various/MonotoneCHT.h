/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Convex hull trick for MIN of lines $kx+b$ when lines are added in
 *  non-increasing order of slope k (equal slopes ok). query(x) needs
 *  non-decreasing x across calls (pops the front, O(1) amortized); qbin(x) works
 *  for any x (binary search) but do not mix it with query. Needs at least one
 *  line before querying; $kx+b$ must fit in ll. For MAX with non-decreasing k:
 *  add(-k, -b) and negate the result. For MIN with increasing k: add(-k, b) and
 *  query(-x) (then x must be non-increasing for query). For arbitrary insertion
 *  order use LineContainer.
 * Usage: CHT h; h.add(-1, 5); h.add(-3, 2); h.query(1);
 * Time: amortized O(1) per add/query, O(\log N) per qbin
 * Status: stress-tested against brute force
 */
#pragma once

struct CHT {
	struct L { ll k, b; ll f(ll x) const { return k * x + b; } };
	deque<L> h;
	static bool bad(L a, L b, L c) { // b useless given a and c
		return (__int128)(c.b - a.b) * (a.k - b.k) <= (__int128)(b.b - a.b) * (a.k - c.k);
	}
	void add(ll k, ll b) {
		L l{k, b};
		if (!h.empty() && h.back().k == k) {
			if (h.back().b <= b) return;
			h.pop_back();
		}
		while (sz(h) >= 2 && bad(h[sz(h)-2], h.back(), l)) h.pop_back();
		h.push_back(l);
	}
	ll query(ll x) {
		assert(!h.empty());
		while (sz(h) >= 2 && h[0].f(x) >= h[1].f(x)) h.pop_front();
		return h[0].f(x);
	}
	ll qbin(ll x) {
		int lo = 0, hi = sz(h) - 1;
		while (lo < hi) {
			int m = (lo + hi) / 2;
			if (h[m].f(x) > h[m+1].f(x)) lo = m + 1; else hi = m;
		}
		return h[lo].f(x);
	}
};
