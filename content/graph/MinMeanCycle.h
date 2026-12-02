/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Karp 1978, A characterization of the minimum cycle mean
 * Description: Minimum mean weight (total weight / number of edges) over all
 *  directed cycles. Edges are \{a, b, w\} for $a \to b$, nodes 0-indexed $< n$.
 *  Returns the exact value as a fraction \{num, den\} with den $> 0$, or
 *  \{1, 0\} if the graph is acyclic. Needs $n^2 \max|w|$ to fit in ll.
 * Usage: auto [p, q] = minMeanCycle(n, eds); // mean = p/q
 * Time: O(VE), memory O(V^2)
 * Status: stress-tested against brute force
 */
#pragma once

pair<ll, ll> minMeanCycle(int n, vector<array<ll, 3>>& eds) {
	const ll I = LLONG_MAX / 4;
	vector<vector<ll>> d(n + 1, vector<ll>(n, I));
	d[0].assign(n, 0);
	rep(k,0,n) for (auto [a, b, w] : eds) if (d[k][a] < I)
		d[k + 1][b] = min(d[k + 1][b], d[k][a] + w);
	auto lt = [](pair<ll, ll> x, pair<ll, ll> y) {
		return (__int128)x.first * y.second <
			(__int128)y.first * x.second;
	};
	pair<ll, ll> r{1, 0};
	rep(v,0,n) if (d[n][v] < I) {
		pair<ll, ll> m{-1, 0};
		rep(k,0,n) if (d[k][v] < I) {
			pair<ll, ll> c{d[n][v] - d[k][v], n - k};
			if (lt(m, c)) m = c;
		}
		if (lt(m, r)) r = m;
	}
	return r;
}
