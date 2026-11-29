/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Minimum spanning forest. Edges are (weight, a, b), nodes 0-indexed.
 *  Returns total weight and indices (into ed) of the chosen edges; fewer than
 *  $n-1$ edges means the graph is disconnected. For a maximum spanning tree negate
 *  weights (or sort descending). The MST path between $u,v$ minimizes the maximum edge
 *  (minimax path); for offline ``can u reach v using edges $\le w$'' queries,
 *  sort queries by $w$ and join edges in the same sweep.
 * Usage: vector<tuple<ll,int,int>> ed; ed.emplace_back(w, a, b);
 *  auto [cost, used] = kruskal(n, ed);
 * Time: O(E \log E)
 * Status: stress-tested against brute force
 */
#pragma once

#include "../data-structures/UnionFind.h"

template<class T>
pair<T, vi> kruskal(int n, const vector<tuple<T, int, int>>& ed) {
	vi id(sz(ed)), res; iota(all(id), 0);
	sort(all(id), [&](int i, int j) { return get<0>(ed[i]) < get<0>(ed[j]); });
	UF uf(n); T w = 0;
	for (int i : id) {
		auto [c, a, b] = ed[i];
		if (uf.join(a, b)) w += c, res.push_back(i);
	}
	return {w, res};
}
