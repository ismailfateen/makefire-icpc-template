/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Dreyfus-Wagner style subset DP (folklore)
 * Description: Minimum Steiner tree: min total weight of a connected
 *  subgraph containing all terminals T, in an undirected graph g with
 *  weights $\ge 0$ (0-indexed, add each edge both ways; multi-edges,
 *  self-loops, repeated terminals fine). Returns INF = LLONG\_MAX/4 if some terminals
 *  are disconnected, 0 if $|T| \le 1$. dp[S][v] = min tree containing
 *  terminals S and v; to recover the tree, store the argmins.
 * Usage: vector<vector<pair<int,ll>>> g(n); // g[a].push_back({b, w})
 *  ll best = steiner(g, {t1, t2, t3});
 * Time: $O(3^k N + 2^k M \log M)$, k = |T|; memory $2^k N$ ll
 * Status: stress-tested vs 2 brutes (edge subsets, vertex subsets +
 *  MST) n<=7, k=0..5 (repeats), zero weights, disconnected; k=10:
 *  n=1e3,m=5e3 0.2s; n=1e4,m=5e4 2.9s, 80MB. k=8,n=1e5,m=2e5 12s
 */
#pragma once

ll steiner(vector<vector<pair<int,ll>>>& g, vi T) {
	const ll INF = LLONG_MAX / 4;
	int n = sz(g), k = sz(T);
	if (k <= 1) return 0;
	vector<vector<ll>> dp(1 << k, vector<ll>(n, INF));
	rep(i,0,k) dp[1 << i][T[i]] = 0;
	rep(S,1,1 << k) {
		auto& d = dp[S];
		for (int A = (S-1) & S; A; A = (A-1) & S) if (A < (S^A))
			rep(v,0,n) d[v] = min(d[v], dp[A][v] + dp[S^A][v]);
		priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
		rep(v,0,n) if (d[v] < INF) pq.push({d[v], v});
		while (!pq.empty()) {
			auto [du, u] = pq.top(); pq.pop();
			if (du != d[u]) continue;
			for (auto [v, w] : g[u]) if (du + w < d[v])
				pq.push({d[v] = du + w, v});
		}
	}
	return dp.back()[T[0]];
}
