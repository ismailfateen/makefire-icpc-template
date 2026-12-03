/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: retrograde analysis (folklore, e.g. cp-algorithms "games on graphs")
 * Description: Two players alternate moving one token along edges of a
 *  directed graph (cycles, self-loops, multi-edges fine); g[u] = list of
 *  v with a move $u \to v$, 0-indexed. Returns res[u] for the player to
 *  move at u: 1 = WIN, -1 = LOSE, 0 = DRAW (infinite play). A state with no
 *  moves is LOSE; to make it WIN instead (misere-like), set res[u] = 1 in
 *  the init loop. dist[u] = number of moves until the game ends under optimal
 *  play (winner hurries, loser stalls); undefined for DRAW.
 * Usage: vi d; vi r = graphGame(g, d); if (r[s] == 1) // first player wins
 * Time: O(N + M)
 * Status: stress-tested vs depth-limited minimax (N<=7, self-loops,
 *  cycles), dist too; N=M=1e6 in 0.25s
 */
#pragma once

vi graphGame(vector<vi>& g, vi& dist) {
	int n = sz(g);
	vector<vi> rg(n);
	vi deg(n), res(n), q;
	dist.assign(n, 0);
	rep(u,0,n) for (int v : g[u]) rg[v].push_back(u);
	rep(u,0,n) if (!(deg[u] = sz(g[u])))
		res[u] = -1, q.push_back(u);
	rep(i,0,sz(q)) {
		int v = q[i];
		for (int u : rg[v]) if (!res[u]) {
			if (res[v] < 0) res[u] = 1;
			else if (!--deg[u]) res[u] = -1;
			else continue;
			dist[u] = dist[v] + 1, q.push_back(u);
		}
	}
	return res;
}
