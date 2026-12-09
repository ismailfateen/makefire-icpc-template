/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: slideMin: res[i] = min of a[i..i+k-1] for every window of length k.
 *  MinQueue is a FIFO queue with push, pop (oldest) and mn() = current minimum.
 *  For max, flip the comparisons (>= becomes <=).
 *  \textbf{Use for} sliding window min/max, DP of the form dp[i] = min over a window of
 *  dp[j] + c.
 * Usage: vi m = slideMin(a, k);
 *  MinQueue q; q.push(x); q.pop(); ll m = q.mn();
 * Time: amortized O(1) per element
 * Status: stress-tested against brute force
 */
#pragma once

vi slideMin(const vi& a, int k) {
	deque<int> q; vi res;
	rep(i,0,sz(a)) {
		while (sz(q) && a[q.back()] >= a[i]) q.pop_back();
		q.push_back(i);
		if (q[0] <= i - k) q.pop_front();
		if (i >= k - 1) res.push_back(a[q[0]]);
	}
	return res;
}

struct MinQueue {
	deque<pair<ll, int>> q; int l = 0, r = 0; // ids [l, r) are in queue
	void push(ll x) {
		while (sz(q) && q.back().first >= x) q.pop_back();
		q.push_back({x, r++});
	}
	void pop() { if (q[0].second == l++) q.pop_front(); }
	ll mn() { return q[0].first; }
	int size() { return r - l; }
};
