/**
 * Author: Simon Lindholm, Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: http://codeforces.com/blog/entry/8219
 * Description: Interval DP $a[i][j] = \min_{i < k < j}(a[i][k] + a[k][j])
 *  + f(i, j)$ for $0 \le i < j \le n$, with $a[i][i+1] = 0$.
 *  If the (minimal) optimal $k$ increases with both $i$ and $j$, it
 *  suffices to search $k$ in $[p[i][j-1], p[i+1][j]]$. Sufficient:
 *  $f(b,c) \le f(a,d)$ and $f(a,c) + f(b,d) \le f(a,d) + f(b,c)$
 *  for all $a \le b \le c \le d$ (e.g. f = (sum of nonneg weights on
 *  [i,j))$^c$, $c \ge 1$). Returns the whole table a.
 *  Closed form dp[l][r] = $\min_{l \le k < r}$ dp[l][k] + dp[k+1][r]
 *  + cost(l, r), dp[l][l] = 0 on n elements: dp[l][r] = a[l][r+1]
 *  with f(i, j) = cost(i, j-1), answer a[0][n].
 *  Consider also: LineContainer (ch. Data structures), monotone queues,
 *  ternary search.
 * Usage: auto a = knuth(n, [\&](int i, int j) { return S[j] - S[i]; });
 *  ll ans = a[0][n]; // merge n piles, S = prefix sums
 * Time: $O(N^2)$
 * Status: stress-tested vs O(n^3) brute (3e4 cases, n<=1, zeros,
 *  ties, 3 cost types); n=3000 in 0.14s (110MB)
 */
#pragma once

template<class F> vector<vector<ll>> knuth(int n, F f) {
	vector<vector<ll>> a(n+1, vector<ll>(n+1));
	vector<vi> p(n+1, vi(n+1));
	rep(i,0,n) p[i][i+1] = i;
	rep(d,2,n+1) for (int i = 0, j = d; j <= n; i++, j++) {
		a[i][j] = LLONG_MAX;
		int hi = min(j - 1, p[i+1][j]);
		rep(k, max(i + 1, p[i][j-1]), hi + 1) {
			ll v = a[i][k] + a[k][j];
			if (v < a[i][j]) a[i][j] = v, p[i][j] = k;
		}
		a[i][j] += f(i, j);
	}
	return a;
}
