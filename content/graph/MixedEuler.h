/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (orient undirected edges via max flow)
 * Description: Orients the undirected edges of a mixed graph so that every
 *  node has in-degree = out-degree. Edges are \{u, v, directed\}, nodes
 *  0-indexed $< n$. Returns the oriented edges (from, to) in input order
 *  (directed ones unchanged), or empty if impossible. An Euler circuit then
 *  exists iff all edges are connected: run eulerWalk on the result.
 * Usage: auto o = mixedEuler(n, eds); vector<vector<pii>> g(n);
 *  rep(i,0,sz(o)) g[o[i].first].push_back({o[i].second, i});
 *  vi cyc = eulerWalk(g, sz(o), src);
 * Time: One Dinic max flow on $n+2$ nodes and $\le E+n$ edges.
 * Status: stress-tested against brute force
 */
#pragma once

#include "Dinic.h"

vector<pii> mixedEuler(int n, vector<array<int, 3>>& eds) {
	Dinic f(n + 2); vi d(n), id; vector<pii> r;
	for (auto [u, v, dir] : eds) {
		d[u]++, d[v]--, r.push_back({u, v});
		id.push_back(sz(f.adj[u]));
		if (!dir && u != v) f.addEdge(u, v, 1);
	}
	ll need = 0;
	rep(i,0,n) {
		if (d[i] & 1) return {};
		if (d[i] > 0) f.addEdge(n, i, d[i] / 2), need += d[i] / 2;
		else f.addEdge(i, n + 1, -d[i] / 2);
	}
	if (f.calc(n, n + 1) < need) return {};
	rep(i,0,sz(eds)) {
		auto [u, v, dir] = eds[i];
		if (!dir && u != v && f.adj[u][id[i]].flow())
			r[i] = {v, u};
	}
	return r;
}
