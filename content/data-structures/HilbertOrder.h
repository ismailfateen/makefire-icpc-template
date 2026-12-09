/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: https://codeforces.com/blog/entry/61203
 * Description: Faster query order for Mo's algorithm: sort the queries
 *  by the position of the point (l, r) on a Hilbert curve. Total pointer
 *  movement is $O(N \sqrt Q)$ with \textbf{no block size to tune}: about
 *  as fast as blocks with the right blk, much faster than a wrong blk.
 *  hilbert(x, y) = index of (x, y) on the curve over
 *  $[0, 2^{lg})^2$ (needs $0 \le x, y < 2^{lg}$). hilbertOrder(Q) returns
 *  the query indices in the order to process them (any l, r convention).
 *  In MoQueries.h's mo(): replace the iota + sort lines by
 *  \texttt{vi s = hilbertOrder(Q);} (keep res = vi(sz(Q))).
 *  \textbf{Use for} any Mo's algorithm that is close to the time limit.
 * Usage: for (int qi : hilbertOrder(Q)) { move L, R to Q[qi]... }
 * Time: $O(Q (\log Q + lg))$ to sort
 * Status: curve checked to be a bijection with unit steps (lg<=6);
 *  Mo distinct-count vs brute (2e3 cases); n=q=2e5: 0.22s vs 0.26s
 *  (blk=n/sqrt q) vs 0.30s (blk=350); n=1e6, q=1e5: 0.9s vs 0.9s vs 5.7s
 */
#pragma once

ll hilbert(int x, int y, int lg = 21) {
	ll d = 0;
	for (int s = 1 << lg; s >>= 1;) {
		int rx = (x & s) > 0, ry = (y & s) > 0;
		d += (ll)s * s * ((3 * rx) ^ ry);
		if (!ry) {
			if (rx) x = ~x, y = ~y;
			swap(x, y);
		}
	}
	return d;
}
vi hilbertOrder(const vector<pii>& Q) {
	vector<ll> h(sz(Q));
	rep(i,0,sz(Q)) h[i] = hilbert(Q[i].first, Q[i].second);
	vi s(sz(Q));
	iota(all(s), 0);
	sort(all(s), [&](int a, int b) { return h[a] < h[b]; });
	return s;
}
