/**
 * Author: Simon Lindholm
 * License: CC0
 * Source: Codeforces
 * Description: Given $a[i] = \min_{lo(i) \le k < hi(i)}(f(i, k))$ where the (minimal)
 *  optimal $k$ is non-decreasing in $i$, solve(L, R) computes $a[i]$ for
 *  $i = L..R-1$. Fill in the struct: lo/hi = range of k (half-open), f(i, k) =
 *  cost of picking k, store(i, k, v) receives the optimal k (smallest on ties)
 *  and v = a[i].
 *  Holds e.g. if cost(k, i) is Monge: $cost(a,c) + cost(b,d) \le
 *  cost(a,d) + cost(b,c)$ for $a \le b \le c \le d$.
 * Usage: // split [0,n) into K parts [k,i), min sum of cost(k,i):
 *  // prv = {0, INF, .., INF}, size n+1; cur same size;
 *  // store: cur[ind] = min(v, INF) (INF about 1e18, no overflow)
 *  rep(j,0,K) DP().solve(0, n+1), swap(prv, cur);
 *  ll ans = prv[n];
 * Time: $O((N + (hi-lo)) \log N)$ per solve
 * Status: stress-tested (3e4 cases, sum$^2$ and equal-pairs cost,
 *  K=1..n, n<=1, all equal) vs O(Kn$^2$) DP; n=1e5,K=20 in 0.08s;
 *  CF 321E
 */
#pragma once

struct DP { // Modify at will:
	int lo(int ind) { return 0; }
	int hi(int ind) { return ind; }
	ll f(int ind, int k) { return prv[k] + cost(k, ind); }
	void store(int ind, int k, ll v) { cur[ind] = min(v, INF); }

	void rec(int L, int R, int LO, int HI) {
		if (L >= R) return;
		int mid = (L + R) >> 1;
		pair<ll, int> best(LLONG_MAX, LO);
		rep(k, max(LO,lo(mid)), min(HI,hi(mid)))
			best = min(best, make_pair(f(mid, k), k));
		store(mid, best.second, best.first);
		rec(L, mid, LO, best.second+1);
		rec(mid+1, R, best.second, HI);
	}
	void solve(int L, int R) { rec(L, R, INT_MIN, INT_MAX); }
};
