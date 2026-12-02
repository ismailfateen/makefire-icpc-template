/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (lower bounds via super source/sink)
 * Description: Flow with lower bounds. Edges are \{u, v, lo, hi\} meaning
 *  $lo \le$ flow on $u \to v$ $\le hi$ (0-indexed nodes $< n$). With s = t = -1
 *  finds any feasible circulation. Otherwise finds the maximum (mx = 1) or
 *  minimum (mx = 0) s-t flow value among flows that obey all bounds and
 *  conserve flow at every node except s, t; the value may be negative.
 *  Returns \{value, flow per edge\}, or value LLONG\_MIN if infeasible.
 * Usage: auto [val, fl] = boundedFlow(n, eds, s, t);
 * Time: Two Dinic runs on $n+2$ nodes and $|eds|+n+1$ edges.
 * Status: stress-tested against brute force
 */
#pragma once

#include "Dinic.h"

pair<ll, vector<ll>> boundedFlow(int n,
		vector<array<ll, 4>>& eds, int s = -1, int t = -1,
		bool mx = 1) {
	Dinic d(n + 2); vector<ll> bal(n), fl; vector<pii> id;
	for (auto [u, v, lo, hi] : eds) {
		id.push_back({u, sz(d.adj[u])}), fl.push_back(lo);
		d.addEdge(u, v, hi - lo), bal[u] -= lo, bal[v] += lo;
	}
	ll need = 0, f = 0;
	rep(i,0,n) {
		if (bal[i] > 0) d.addEdge(n, i, bal[i]), need += bal[i];
		else d.addEdge(i, n + 1, -bal[i]);
	}
	if (s >= 0) d.addEdge(t, s, 1e18, 1e18);
	if (d.calc(n, n + 1) < need) return {LLONG_MIN, {}};
	if (s >= 0) {
		auto& e = d.adj[t].back();
		f = e.oc - e.c, e.c = d.adj[s][e.rev].c = 0;
		f += mx ? d.calc(s, t) : -d.calc(t, s);
	}
	rep(i,0,sz(eds)) {
		auto [u, j] = id[i];
		fl[i] += d.adj[u][j].flow();
	}
	return {f, fl};
}
