/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (saturate negative edges, then MCMF)
 * Description: Min-cost circulation with lower bounds; negative costs and
 *  negative cycles are allowed. Edges are \{u, v, lo, hi, cost\}, nodes
 *  0-indexed $< n$. Every node must conserve flow. Returns \{min cost, flow per
 *  edge\}, or cost INF if no feasible circulation exists. For an s-t flow of
 *  exactly k units add \{t, s, k, k, 0\}; for min-cost flow of any amount,
 *  \{t, s, 0, INF, 0\}; for max flow, give that edge cost $-$big.
 * Usage: auto [cost, fl] = minCostCirc(n, eds);
 * Time: One MCMF run with $F = \sum$ of lower bounds and negative-edge caps.
 * Status: stress-tested against brute force
 */
#pragma once

#include "MinCostMaxFlow.h"

pair<ll, vector<ll>> minCostCirc(int n,
		vector<array<ll, 5>>& eds) {
	MCMF mf(n + 2); vector<ll> bal(n), fl;
	vector<pii> id; ll c0 = 0;
	for (auto [u, v, lo, hi, c] : eds) {
		ll x = c < 0 ? hi : lo;
		fl.push_back(x), c0 += x * c, bal[u] -= x, bal[v] += x;
		if (c < 0) swap(u, v);
		id.push_back({u == v ? -1 : (int)u, sz(mf.ed[u])});
		mf.addEdge(u, v, hi - lo, abs(c));
	}
	ll need = 0;
	rep(i,0,n) {
		if (bal[i] > 0) mf.addEdge(n, i, bal[i], 0), need += bal[i];
		else mf.addEdge(i, n + 1, -bal[i], 0);
	}
	auto [f, c] = mf.maxflow(n, n + 1);
	if (f < need) return {INF, {}};
	rep(i,0,sz(eds)) if (auto [u, j] = id[i]; u >= 0)
		fl[i] += (eds[i][4] < 0 ? -1 : 1) * mf.ed[u][j].flow;
	return {c0 + c, fl};
}
