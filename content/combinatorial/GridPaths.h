/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (inclusion-exclusion over sorted obstacles)
 * Description: Number of monotone lattice paths from (0, 0) to (H, W)
 *  (steps (+1, 0) or (0, +1)) visiting no blocked point of b, mod MOD.
 *  Points are (row, col) with $0 \le$ row $\le H$, $0 \le$ col $\le W$;
 *  b may contain duplicates, (0, 0), (H, W) (then the answer is 0) and
 *  points outside the rectangle (ignored). Needs init() from
 *  Combinatorics.h and $H + W < N$. f[i] = paths to b[i] avoiding
 *  all earlier (smaller in sorted order) blocked points; the target
 *  is appended last. Paths $(r_1, c_1) \to (r_2, c_2)$ =
 *  $\binom{r_2 - r_1 + c_2 - c_1}{r_2 - r_1}$, which C() makes 0
 *  when a coordinate decreases. For a start other than (0, 0) shift
 *  all points.
 * Usage: init(); ll ans = gridPaths(H, W, blocked);
 * Time: $O(k^2)$ for k blocked points (+ O(N) init)
 * Status: stress-tested vs grid DP (3e4 grids, H, W in [0, 8],
 *  blocked start / end, duplicates, outside points, k = 0);
 *  symmetric check (H, W swapped); H = W = 1e6, k = 3000 in 0.04s
 */
#pragma once

#include "../number-theory/Combinatorics.h"

ll gridPaths(int H, int W, vector<pii> b) {
	b.erase(remove_if(all(b), [&](pii p) { return p.first < 0 ||
		p.second < 0 || p.first > H || p.second > W; }), b.end());
	sort(all(b)), b.erase(unique(all(b)), b.end());
	b.push_back({H, W});
	auto ways = [&](pii s, pii t) { int dr = t.first - s.first;
		return C(dr + t.second - s.second, dr); };
	vector<ll> f(sz(b));
	rep(i,0,sz(b)) {
		f[i] = ways({0, 0}, b[i]);
		rep(j,0,i) f[i] = (f[i] - f[j] * ways(b[j], b[i])) % MOD;
	}
	return (f.back() + MOD) % MOD;
}
