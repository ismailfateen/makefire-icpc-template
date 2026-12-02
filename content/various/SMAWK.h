/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Aggarwal, Klawe, Moran, Shor, Wilber (1987)
 * Description: Leftmost minimum of every row of an implicit n x m matrix
 *  f(i, j) that is totally monotone, e.g. Monge
 *  ($f(i,j) + f(i+1,j+1) \le f(i,j+1) + f(i+1,j)$). Returns the column of
 *  each row's leftmost min (0-indexed). f is called $O(n + m)$ times.
 *  Typical use: $dp[i] = \min_j dp'[j] + cost(j, i)$ with Monge cost
 *  (set f to INF where j is not allowed, keeping it Monge, e.g. j > i).
 * Usage: vi arg = smawk(n, m, [\&](int i, int j) { return a[i][j]; });
 * Time: O(n + m)
 * Status: stress-tested against brute force
 */
#pragma once

template<class F> vi smawk(int n, int m, F f) {
	auto go = [&](const vi& r, const vi& c, auto& self) -> vi {
		int k = sz(r);
		if (!k) return {};
		vi s, r2, ans(k);
		for (int j : c) {
			for (int t; (t = sz(s)) &&
					f(r[t - 1], j) < f(r[t - 1], s.back());)
				s.pop_back();
			if (sz(s) < k) s.push_back(j);
		}
		for (int i = 1; i < k; i += 2) r2.push_back(r[i]);
		vi a = self(r2, s, self);
		rep(i,0,sz(a)) ans[2 * i + 1] = a[i];
		for (int i = 0, j = 0; i < k; i += 2) {
			int e = i + 1 < k ? ans[i + 1] : s.back();
			ans[i] = s[j];
			while (s[j] != e)
				if (f(r[i], s[++j]) < f(r[i], ans[i])) ans[i] = s[j];
		}
		return ans;
	};
	vi r(n), c(m);
	iota(all(r), 0), iota(all(c), 0);
	return go(r, c, go);
}
