/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Edmonds-Johnson (T-join of odd vertices)
 * Description: Length of the shortest closed walk using every edge of an
 *  undirected graph at least once. Edges are \{u, v, w\} with $w \ge 0$, nodes
 *  0-indexed $< n$; multi-edges and loops are fine. The non-isolated nodes
 *  must be connected (check with UnionFind). Pairs up the k odd-degree nodes
 *  by bitmask DP over shortest distances, so k must be small ($\le 22$).
 * Usage: ll len = chinesePostman(n, eds);
 * Time: O(k E \log V + 2^k k)
 * Status: stress-tested against brute force
 */
#pragma once

ll chinesePostman(int n, vector<array<ll, 3>>& eds) {
	vector<vector<pair<int, ll>>> g(n); vi deg(n), odd; ll s = 0;
	for (auto [u, v, w] : eds) {
		g[u].emplace_back(v, w), g[v].emplace_back(u, w);
		deg[u]++, deg[v]++, s += w;
	}
	rep(i,0,n) if (deg[i] & 1) odd.push_back(i);
	int k = sz(odd);
	vector<vector<ll>> D;
	for (int o : odd) {
		vector<ll> d(n, LLONG_MAX / 4), r;
		priority_queue<pair<ll, int>> pq;
		pq.push({d[o] = 0, o});
		while (sz(pq)) {
			auto [du, u] = pq.top(); pq.pop();
			if (-du > d[u]) continue;
			for (auto [v, w] : g[u]) if (d[u] + w < d[v])
				pq.push({-(d[v] = d[u] + w), v});
		}
		for (int x : odd) r.push_back(d[x]);
		D.push_back(r);
	}
	vector<ll> dp(1 << k, LLONG_MAX / 4); dp[0] = 0;
	rep(m,1,1 << k) {
		int i = __builtin_ctz(m);
		rep(j,i+1,k) if (m >> j & 1)
			dp[m] = min(dp[m], dp[m ^ 1 << i ^ 1 << j] + D[i][j]);
	}
	return s + dp.back();
}
