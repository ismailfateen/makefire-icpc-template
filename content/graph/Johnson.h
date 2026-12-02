/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Johnson 1977
 * Description: All-pairs shortest paths in a sparse directed graph with
 *  negative edge weights. Edges are \{a, b, w\} for $a \to b$, nodes 0-indexed
 *  $< n$. Returns d[s][t] (LLONG\_MAX if unreachable), or an empty matrix if
 *  there is a negative cycle anywhere. Reweights with Bellman-Ford potentials
 *  so that $w + h[a] - h[b] \ge 0$, then runs Dijkstra from every node.
 * Usage: auto d = johnson(n, eds);
 * Time: O(VE \log V)
 * Status: stress-tested against Floyd-Warshall
 */
#pragma once

vector<vector<ll>> johnson(int n, vector<array<ll, 3>>& eds) {
	vector<ll> h(n);
	vector<vector<pair<int, ll>>> g(n);
	rep(i,0,n + 1) {
		bool ch = 0;
		for (auto [a, b, w] : eds) if (h[a] + w < h[b])
			h[b] = h[a] + w, ch = 1;
		if (!ch) break;
		if (i == n) return {};
	}
	for (auto [a, b, w] : eds)
		g[a].emplace_back(b, w + h[a] - h[b]);
	vector<vector<ll>> D(n, vector<ll>(n, LLONG_MAX));
	rep(s,0,n) {
		auto& d = D[s];
		priority_queue<pair<ll, int>> pq;
		pq.push({d[s] = 0, s});
		while (sz(pq)) {
			auto [du, u] = pq.top(); pq.pop();
			if (-du > d[u]) continue;
			for (auto [v, w] : g[u]) if (d[u] + w < d[v])
				pq.push({-(d[v] = d[u] + w), v});
		}
		rep(t,0,n) if (d[t] < LLONG_MAX) d[t] += h[t] - h[s];
	}
	return D;
}
