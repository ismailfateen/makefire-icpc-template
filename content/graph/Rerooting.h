/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Generic rerooting DP: computes a tree DP for every choice of root.
 *  g[u] holds (v, x) where x is the edge weight/id (anything, passed to up).
 *  op must be associative and commutative with identity e. up(acc, v, x) turns acc
 *  (op of contributions of all of v's children) into the contribution of the subtree
 *  rooted at v to its parent through edge x. Returns res[v] = op of the
 *  contributions of all neighbours of v when v is the root (apply a final up-like
 *  step yourself if needed). Iterative BFS order, so no stack-depth problem.
 *  Tree must be connected, nodes 0..n-1, $n \ge 1$.
 *  Example (sum of distances): T = pair(cnt, sum), op = componentwise +,
 *  up(a,v,w) = (a.cnt+1, a.sum + w*(a.cnt+1)); answer for v is res[v].second.
 *  For eccentricity: T = ll, op = max, e = 0, up(a,v,w) = a + w.
 * Usage: typedef pair<ll, ll> P; // sum of distances
 *  auto res = reroot(g, P{0, 0}, [](P a, P b) { return P{a.first + b.first,
 *  a.second + b.second}; }, [](P a, int v, int w) { return P{a.first + 1,
 *  a.second + (ll)w * (a.first + 1)}; });
 * Time: O(N) calls to op and up
 * Status: stress-tested against brute force
 */
#pragma once

template<class T, class Op, class Up>
vector<T> reroot(vector<vector<pii>>& g, T e, Op op, Up up) {
	int n = sz(g); vi ord{0}, par(n, -1), pw(n);
	rep(i,0,n) for (auto [v, w] : g[ord[i]]) if (v != par[ord[i]])
		par[v] = ord[i], pw[v] = w, ord.push_back(v);
	vector<T> dn(n, e), pu(n, e), res(n, e);
	for (int i = n; --i;) {
		int v = ord[i];
		dn[par[v]] = op(dn[par[v]], up(dn[v], v, pw[v]));
	}
	for (int v : ord) {
		int k = sz(g[v]);
		vector<T> c(k, e), pre(k + 1, e);
		rep(j,0,k) {
			auto [u, w] = g[v][j];
			c[j] = u == par[v] ? pu[v] : up(dn[u], u, w);
			pre[j + 1] = op(pre[j], c[j]);
		}
		res[v] = pre[k];
		T suf = e;
		for (int j = k; j--;) {
			auto [u, w] = g[v][j];
			if (u != par[v]) pu[u] = up(op(pre[j], suf), v, w);
			suf = op(c[j], suf);
		}
	}
	return res;
}
