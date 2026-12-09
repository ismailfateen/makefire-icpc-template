/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (two multisets)
 * Description: Multiset of integers with insert(x), erase(x) (x must be
 *  present, removes one copy), median() = lower median (the
 *  $\lceil k/2 \rceil$-th smallest of the k elements, needs $k \ge 1$) and
 *  cost() = $\sum |x - \mathrm{median}|$ = min cost to make all equal
 *  with $\pm 1$ steps (0 if empty). Invariant: lo holds the
 *  $\lceil k/2 \rceil$ smallest, sl/sh are the sums of lo/hi.
 *  \textbf{Use for} sliding window median, min total $\pm 1$ moves to make a window
 *  equal.
 * Usage: SlidingMedian s; rep(i,0,n) { s.insert(a[i]);
 *  if (i >= k) s.erase(a[i-k]); if (i >= k-1) ans = s.cost(); }
 * Time: $O(\log N)$ per operation
 * Status: stress-tested vs sorting brute (sliding windows, many
 *  equal values, k=1, emptying); n=2e5 window in 0.03s
 */
#pragma once

struct SlidingMedian {
	multiset<ll> lo, hi;
	ll sl = 0, sh = 0;
	void fix() {
		if (sz(lo) > sz(hi) + 1) {
			auto it = prev(lo.end());
			sl -= *it, sh += *it, hi.insert(*it), lo.erase(it);
		}
		if (sz(lo) < sz(hi)) {
			auto it = hi.begin();
			sh -= *it, sl += *it, lo.insert(*it), hi.erase(it);
		}
	}
	void insert(ll x) {
		if (lo.empty() || x <= *lo.rbegin()) lo.insert(x), sl += x;
		else hi.insert(x), sh += x;
		fix();
	}
	void erase(ll x) {
		auto it = lo.find(x);
		if (it != lo.end()) lo.erase(it), sl -= x;
		else hi.erase(hi.find(x)), sh -= x;
		fix();
	}
	ll median() { return *lo.rbegin(); }
	ll cost() {
		if (lo.empty()) return 0;
		ll m = median();
		return m * sz(lo) - sl + sh - m * sz(hi);
	}
};
