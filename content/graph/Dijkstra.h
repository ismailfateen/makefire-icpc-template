/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Dijkstra from s on non-negative weights, and 0-1 BFS for weights in $\{0, 1\}$.
 *  Unreachable = INF. par[v] = previous vertex on a shortest path (-1 for s / unreachable).
 *  For multi-source, push every source with distance 0.
 * Usage: vector<vector<pair<int,ll>>> g(n); g[a].push_back({b, w});
 *  vector<ll> d = dijkstra(g, s, par);
 * Time: O((V + E) \log V), 0-1 BFS O(V + E)
 * Status: CSES; stress-tested vs Bellman-Ford (n<=9, 0 weights, multi-
 *  edges, self-loops, unreachable, par[] path sums checked); n=m=2e5
 *  0.03s, n=2e5 m=1e6 0.1s, bfs01 n=m=1e6 0.08s
 */
#pragma once

const ll INF = LLONG_MAX / 4;
vector<ll> dijkstra(vector<vector<pair<int,ll>>>& g, int s, vi& par) {
	vector<ll> d(sz(g), INF); par.assign(sz(g), -1);
	priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
	pq.push({d[s] = 0, s});
	while (!pq.empty()) {
		auto [du, u] = pq.top(); pq.pop();
		if (du != d[u]) continue;
		for (auto [v, w] : g[u]) if (du + w < d[v])
			par[v] = u, pq.push({d[v] = du + w, v});
	}
	return d;
}
vector<ll> bfs01(vector<vector<pair<int,ll>>>& g, int s) {
	vector<ll> d(sz(g), INF); deque<int> q{s}; d[s] = 0;
	while (!q.empty()) {
		int u = q.front(); q.pop_front();
		for (auto [v, w] : g[u]) if (d[u] + w < d[v]) {
			d[v] = d[u] + w;
			w ? q.push_back(v) : q.push_front(v);
		}
	}
	return d;
}
