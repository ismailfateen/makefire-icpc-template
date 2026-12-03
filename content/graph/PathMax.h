/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (binary lifting)
 * Description: Binary lifting on a weighted tree (connected, 0-indexed,
 *  g[u] = \{(v, w)\}, both directions), rooted at r. query(u, v) returns
 *  \{lca(u, v), max edge weight on the path u-v\} (ID = LLONG\_MIN if u = v).
 *  For min use min and ID = LLONG\_MAX, for sum use + and ID = 0 (f must be
 *  commutative). d[v] = depth. MST uses (T = MST of the graph):
 *  edge (u, v, w) $\notin T$ is in some MST iff w = query(u, v).second
 *  (tree edges always are); second-best MST = min over non-tree edges
 *  of cost(T) + w - pathmax(u, v) (non-strict; for strictly larger also keep
 *  the 2nd largest distinct max per jump).
 * Usage: PathMax pm(g); auto [l, mx] = pm.query(u, v);
 * Time: $O(N \log N)$ build, $O(\log N)$ per query
 * Status: stress-tested vs path walk (max/min/sum, N=1..60), MST claims
 *  vs all spanning trees; N=Q=2e5 build+queries 0.08s
 */
#pragma once

struct PathMax {
	typedef ll T;
	static constexpr T ID = LLONG_MIN;
	static T f(T a, T b) { return max(a, b); }
	int L = 1; vi d; vector<vi> up; vector<vector<T>> mx;
	PathMax(vector<vector<pair<int, T>>>& g, int r = 0)
			: d(sz(g)) {
		int n = sz(g);
		while ((1 << L) < n) L++;
		up.assign(L, vi(n, r)), mx.assign(L, vector<T>(n, ID));
		vi q{r}, vis(n);
		vis[r] = 1;
		rep(i,0,sz(q)) for (auto [v, w] : g[q[i]]) if (!vis[v]) {
			vis[v] = 1, d[v] = d[q[i]] + 1;
			up[0][v] = q[i], mx[0][v] = w, q.push_back(v);
		}
		rep(k,1,L) rep(v,0,n) {
			int m = up[k-1][v];
			up[k][v] = up[k-1][m];
			mx[k][v] = f(mx[k-1][v], mx[k-1][m]);
		}
	}
	pair<int, T> query(int u, int v) {
		T r = ID;
		if (d[u] < d[v]) swap(u, v);
		for (int k = L; k--;) if (d[u] - (1 << k) >= d[v])
			r = f(r, mx[k][u]), u = up[k][u];
		if (u == v) return {u, r};
		for (int k = L; k--;) if (up[k][u] != up[k][v]) {
			r = f(r, f(mx[k][u], mx[k][v]));
			u = up[k][u], v = up[k][v];
		}
		return {up[0][u], f(r, f(mx[0][u], mx[0][v]))};
	}
};
