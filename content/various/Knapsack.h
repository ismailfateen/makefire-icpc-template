/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Knapsack variants with capacity W, weights w, values v (items
 *  0-indexed). Returns dp where dp[c] = max value with total weight $\le c$ for
 *  $0 \le c \le W$ (for "exactly c" init dp to -INF except dp[0] = 0).
 *  knap01: each item once (capacity loop goes DOWN). knapUnbounded: unlimited
 *  copies (loop goes UP, weights $\ge 1$). knapBounded: cnt[i] copies, split into
 *  1, 2, 4, ..., rest pieces then 0/1. subsetSum: bit s set iff some subset has
 *  sum s (MAXS > total sum). If many equal weights, first merge: while weight x
 *  occurs $\ge 3$ times, turn two copies into one 2x, so there are
 *  $O(\sqrt{S})$ items. Also see FastKnapsack for max reachable sum $\le t$.
 * Usage: vector<ll> dp = knap01(w, v, W); ll best = dp[W];
 *  auto b = subsetSum(w); bool can = b[s];
 * Time: 0/1, unbounded: O(NW); bounded: O(W \sum \log cnt_i); subsetSum: O(N S / 64)
 * Status: stress-tested against brute force
 */
#pragma once

vector<ll> knap01(const vi& w, const vector<ll>& v, int W) {
	vector<ll> dp(W + 1);
	rep(i,0,sz(w)) for (int c = W; c >= w[i]; c--)
		dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
	return dp;
}
vector<ll> knapUnbounded(const vi& w, const vector<ll>& v, int W) {
	vector<ll> dp(W + 1);
	rep(i,0,sz(w)) for (int c = w[i]; c <= W; c++)
		dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
	return dp;
}
vector<ll> knapBounded(const vi& w, const vector<ll>& v, const vi& cnt, int W) {
	vi w2; vector<ll> v2;
	rep(i,0,sz(w)) for (int k = 1, c = cnt[i]; c > 0; k *= 2) {
		int t = min(k, c); c -= t;
		w2.push_back(t * w[i]); v2.push_back(t * v[i]);
	}
	return knap01(w2, v2, W);
}
const int MAXS = 100001;
bitset<MAXS> subsetSum(const vi& w) {
	bitset<MAXS> b; b[0] = 1;
	for (int x : w) b |= b << x;
	return b;
}
