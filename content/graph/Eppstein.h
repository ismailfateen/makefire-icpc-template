/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Eppstein 1998, Finding the k shortest paths (persistent heaps)
 * Description: The k smallest lengths of s-t walks (nodes/edges may repeat),
 *  sorted; fewer if fewer exist. g[u] = list of (v, w) for edges $u \to v$,
 *  $w \ge 0$, nodes 0-indexed. Like KShortestWalks but for one target and
 *  much faster for large k. Each walk = shortest-path tree to t plus a
 *  sequence of sidetrack edges kept in persistent leftist heaps.
 * Usage: vector<ll> d = eppstein(g, s, t, k);
 * Time: O((E + k) \log E), memory O(E \log E)
 * Status: stress-tested against KShortestWalks
 */
#pragma once

vector<ll> eppstein(vector<vector<pii>>& g, int s, int t,
		int k) {
	int n = sz(g); const ll I = LLONG_MAX / 4;
	vector<vector<array<int, 3>>> rg(n);
	rep(u,0,n) rep(j,0,sz(g[u])) rg[g[u][j].first].push_back(
			{u, g[u][j].second, j});
	vector<ll> d(n, I), key{0};
	vi pe(n, -1), ord, to{0}, L{0}, R{0}, rk{0}, H(n);
	priority_queue<pair<ll, int>> pq;
	pq.push({d[t] = 0, t});
	while (sz(pq)) {
		auto [du, v] = pq.top(); pq.pop();
		if (-du > d[v]) continue;
		ord.push_back(v);
		for (auto [u, w, j] : rg[v]) if (d[v] + w < d[u])
			d[u] = d[v] + w, pe[u] = j, pq.push({-d[u], u});
	}
	auto mg = [&](int a, int b, auto& f) -> int {
		if (!a || !b) return a ^ b;
		if (key[a] > key[b]) swap(a, b);
		int c = sz(key);
		key.push_back(key[a]), to.push_back(to[a]);
		L.push_back(L[a]), R.push_back(R[a]), rk.push_back(0);
		int x = f(R[c], b, f); R[c] = x;
		if (rk[L[c]] < rk[R[c]]) swap(L[c], R[c]);
		rk[c] = rk[R[c]] + 1;
		return c;
	};
	for (int u : ord) {
		int h = pe[u] < 0 ? 0 : H[g[u][pe[u]].first];
		rep(j,0,sz(g[u])) if (j != pe[u]) {
			auto [v, w] = g[u][j];
			if (d[v] == I) continue;
			key.push_back(w + d[v] - d[u]), to.push_back(v);
			L.push_back(0), R.push_back(0), rk.push_back(1);
			h = mg(h, sz(key) - 1, mg);
		}
		H[u] = h;
	}
	if (d[s] == I || !k) return {};
	vector<ll> r{d[s]};
	priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> q;
	if (H[s]) q.push({d[s] + key[H[s]], H[s]});
	while (sz(q) && sz(r) < k) {
		auto [c, x] = q.top(); q.pop();
		r.push_back(c);
		for (int y : {L[x], R[x]}) if (y)
			q.push({c - key[x] + key[y], y});
		if (int y = H[to[x]]) q.push({c + key[y], y});
	}
	return r;
}
