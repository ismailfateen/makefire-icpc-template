/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore (CSES Flight Routes)
 * Description: d[v] = the k smallest lengths of walks from s to v, sorted (walks may
 *  repeat nodes; fewer than k entries if fewer exist). g[u] holds (v, w) for a
 *  directed edge u $\to$ v, int $w \ge 0$. Each node is popped at most k times.
 * Usage: auto d = kShortest(g, 0, k); // d[n-1] = k best lengths to n-1
 * Time: O(k (V + E) \log(kE))
 * Status: stress-tested against brute force
 */
#pragma once

vector<vector<ll>> kShortest(vector<vector<pii>>& g, int s, int k) {
	vector<vector<ll>> d(sz(g));
	priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
	pq.push({0, s});
	while (sz(pq)) {
		auto [w, u] = pq.top(); pq.pop();
		if (sz(d[u]) == k) continue;
		d[u].push_back(w);
		for (auto [v, c] : g[u]) if (sz(d[v]) < k) pq.push({w + c, v});
	}
	return d;
}
