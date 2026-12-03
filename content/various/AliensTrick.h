/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: IOI 2016 Aliens; WQS binary search / Lagrangian relaxation
 * Description: Let g(c) = min cost using exactly c "items", convex
 *  in c ($g(c+1)-g(c)$ non-decreasing) with integer costs. solve($\lambda$)
 *  must return the pair ($\min_c g(c) + \lambda c$, the \textbf{smallest}
 *  c attaining it) (dp on pairs (val, cnt), compare lexicographically,
 *  each item adds $\lambda$). Returns g(k).
 *  [lo, hi] must contain $-(g(c+1)-g(c))$ for all c; safe: $\pm$(max
 *  |marginal cost| + 1). k must be feasible. Beware overflow of
 *  $\lambda \cdot c$. Maximize concave h(c): solve returns the pair
 *  ($-\max_c(h(c) - \lambda c)$, smallest such c); answer = -aliens(..).
 * Usage: ll ans = aliens(k, -C, C, [\&](ll lam) { ...
 *  return pair<ll, int>(best, cnt); });
 * Time: $O(\log(hi - lo))$ calls of solve
 * Status: stress-tested vs exact DP (2 problems: k segments min sum$^2$,
 *  k non-adjacent max sum; 4e4 cases, ties, k=0/1/max, negatives);
 *  n=1e5 O(n) solve in 0.01s, matches regret-greedy
 */
#pragma once

template<class F> ll aliens(int k, ll lo, ll hi, F solve) {
	while (lo < hi) {
		ll m = lo + (hi - lo) / 2;
		if (solve(m).second <= k) hi = m;
		else lo = m + 1;
	}
	return solve(lo).first - lo * k;
}
