/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore (CSES Cycle Finding)
 * Description: Finds a negative cycle anywhere in the graph (every node starts at
 *  distance 0, like a virtual source). Returns its nodes in order along the edges
 *  (the last one has an edge back to the first), or empty if there is none.
 *  Edges are \{a, b, w\} for $a \to b$ with weight w.
 * Time: O(VE)
 * Status: stress-tested against brute force
 */
#pragma once

vi negCycle(int n, vector<array<ll, 3>>& eds) {
	vector<ll> d(n); vi p(n, -1); int x = -1;
	rep(i,0,n) {
		x = -1;
		for (auto [a, b, w] : eds) if (d[a] + w < d[b])
			d[b] = d[a] + w, p[b] = (int)a, x = (int)b;
	}
	if (x == -1) return {};
	rep(i,0,n) x = p[x]; // now surely on the cycle
	vi c = {x};
	for (int v = p[x]; v != x; v = p[v]) c.push_back(v);
	reverse(all(c));
	return c;
}
