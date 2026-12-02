/**
 * Author: Simon Lindholm
 * Date: 2015-02-23
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Bellman-Ford_algorithm
 * Description: Shortest paths from s in a directed graph with possibly negative
 *  weights. nodes must have size n (0-indexed); eds are edges \{a, b, w\} for
 *  a $\to$ b with int w (sorted in place). Afterwards nodes[v].dist is the
 *  distance, inf = LLONG\_MAX if unreachable, -inf if v can be reached through
 *  a negative cycle reachable from s; nodes[v].prev = predecessor on a shortest
 *  path (-1 if none). Assumes $V^2 \max |w_i| < 2^{63}$ (roughly).
 * Usage: vector<Node> nodes(n); vector<Ed> eds = {{0, 1, -3}};
 *  bellmanFord(nodes, eds, 0); ll d = nodes[1].dist;
 * Time: O(VE)
 * Status: Tested on kattis:shortestpath3
 */
#pragma once

const ll inf = LLONG_MAX;
struct Ed { int a, b, w, s() { return a < b ? a : -a; }};
struct Node { ll dist = inf; int prev = -1; };

void bellmanFord(vector<Node>& nodes, vector<Ed>& eds, int s) {
	nodes[s].dist = 0;
	sort(all(eds), [](Ed a, Ed b) { return a.s() < b.s(); });

	int lim = sz(nodes) / 2 + 2; // /3+100 with shuffled vertices
	rep(i,0,lim) for (Ed ed : eds) {
		Node cur = nodes[ed.a], &dest = nodes[ed.b];
		if (abs(cur.dist) == inf) continue;
		ll d = cur.dist + ed.w;
		if (d < dest.dist) {
			dest.prev = ed.a;
			dest.dist = (i < lim-1 ? d : -inf);
		}
	}
	rep(i,0,lim) for (Ed e : eds) {
		if (nodes[e.a].dist == -inf)
			nodes[e.b].dist = -inf;
	}
}
