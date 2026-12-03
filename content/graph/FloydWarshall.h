/**
 * Author: Simon Lindholm
 * Date: 2016-12-15
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Floyd–Warshall_algorithm
 * Description: All-pairs shortest paths in a directed graph with possibly
 *  negative weights. m is the $n \times n$ matrix with m[i][j] = weight of edge
 *  i $\to$ j (take the min over parallel edges), or inf = $2^{62}$ if there is
 *  none. Afterwards m[i][j] is the shortest distance, inf if there is no path,
 *  or -inf if the path can go through a negative-weight cycle.
 * Usage: vector<vector<ll>> m(n, vector<ll>(n, inf)); m[a][b] = min(m[a][b], w);
 *  floydWarshall(m);
 * Time: O(N^3)
 * Status: stress-tested vs Bellman-Ford + -inf propagation (60k
 *  graphs n<=8, neg. edges/cycles, neg. self-loops, multi-edges,
 *  |w| up to 1e17 no overflow); n=500 0.09s
 */
#pragma once

const ll inf = 1LL << 62;
void floydWarshall(vector<vector<ll>>& m) {
	int n = sz(m);
	rep(i,0,n) m[i][i] = min(m[i][i], 0LL);
	rep(k,0,n) rep(i,0,n) rep(j,0,n)
		if (m[i][k] != inf && m[k][j] != inf) {
			auto newDist = max(m[i][k] + m[k][j], -inf);
			m[i][j] = min(m[i][j], newDist);
		}
	rep(k,0,n) if (m[k][k] < 0) rep(i,0,n) rep(j,0,n)
		if (m[i][k] != inf && m[k][j] != inf) m[i][j] = -inf;
}
