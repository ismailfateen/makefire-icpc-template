/**
 * Author: Unknown
 * Date: 2002-09-13
 * Source: predates tinyKACTL
 * Description: Topological sort (Kahn) of a directed graph, gr[u] = list of v
 *  for edges u $\to$ v (0-indexed). Returns an order of the vertices in which all
 *  edges go from left to right. If there are cycles, the returned list has size
 *  smaller than $n$: nodes on cycles and nodes reachable from them are missing.
 * Usage: vi ord = topoSort(gr); bool isDag = sz(ord) == sz(gr);
 * Time: $O(|V|+|E|)$
 * Status: stress-tested
 */
#pragma once

vi topoSort(const vector<vi>& gr) {
	vi indeg(sz(gr)), q;
	for (auto& li : gr) for (int x : li) indeg[x]++;
	rep(i,0,sz(gr)) if (indeg[i] == 0) q.push_back(i);
	rep(j,0,sz(q)) for (int x : gr[q[j]])
		if (--indeg[x] == 0) q.push_back(x);
	return q;
}
