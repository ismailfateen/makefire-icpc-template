/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: 2-colours an undirected graph with BFS. Returns colours (0/1 per node) or
 *  an empty vector if there is an odd cycle. If cyc is given and the graph is not
 *  bipartite, *cyc gets an odd cycle as a vertex list (consecutive ones adjacent, last
 *  adjacent to first; a self-loop gives one vertex). Its length is at most $2d+1$ for BFS
 *  depth $d$ but it is NOT necessarily the shortest odd cycle (for that, BFS from every node).
 * Usage: vi odd; vi col = bipartite(g, \&odd);
 * Time: O(V + E)
 * Status: stress-tested against brute force
 */
#pragma once

vi bipartite(vector<vi>& g, vi* cyc = 0) {
	int n = sz(g); vi c(n, -1), p(n, -1);
	rep(s,0,n) if (c[s] < 0) {
		c[s] = 0; vi q{s};
		rep(i,0,sz(q)) for (int v : g[q[i]]) {
			int u = q[i];
			if (c[v] < 0) c[v] = c[u] ^ 1, p[v] = u, q.push_back(v);
			else if (c[v] == c[u]) {
				if (cyc) { // u, v have equal BFS depth
					vi a, b; int x = u, y = v;
					while (x != y) a.push_back(x), b.push_back(y), x = p[x], y = p[y];
					a.push_back(x); a.insert(a.end(), b.rbegin(), b.rend());
					*cyc = a;
				}
				return {};
			}
		}
	}
	return c;
}
