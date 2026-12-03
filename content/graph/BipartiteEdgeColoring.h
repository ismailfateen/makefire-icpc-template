/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Konig's line coloring theorem, alternating path swaps
 * Description: Colors the edges of a bipartite multigraph with exactly
 *  D = max degree colors $0 \dots D-1$ so that edges sharing an
 *  endpoint differ. Left nodes $0 \dots L-1$, right nodes
 *  $0 \dots R-1$, ed[i] = (left, right); parallel edges ok. Returns
 *  col[i] for ed[i]. Each color class is a matching; a D-regular
 *  bipartite multigraph splits into D perfect matchings.
 * Usage: vi col = bipEdgeColoring(L, R, ed); // vector<pii>
 * Time: $O(M (N + D))$, memory $O((L+R) D)$
 * Status: stress-tested (50k random multigraphs L,R<=8 incl. empty,
 *  complete, heavy parallel: proper, exactly D colors; D-regular: each
 *  class perfect); m=2e5: L=R=2000 0.05s, L=R=50 (D=4e3) 0.21s,
 *  L=20, R=4000 (D=1e4) 0.38s
 */
#pragma once

vi bipEdgeColoring(int L, int R, const vector<pii>& ed) {
	int m = sz(ed), D = 0; vi A(m), B(m), deg(L + R), col(m);
	rep(i,0,m) {
		A[i] = ed[i].first, B[i] = L + ed[i].second;
		D = max({D, ++deg[A[i]], ++deg[B[i]]});
	}
	vector<vi> h(L + R, vi(D, -1)); // h[x][c]: edge, color c
	auto fr = [&](int x) {
		int c = 0;
		while (h[x][c] >= 0) c++;
		return c;
	};
	rep(i,0,m) {
		int u = A[i], v = B[i], c = fr(u), d = fr(v);
		vi p;
		for (int x = v, k = c; h[x][k] >= 0; k ^= c ^ d) {
			int e = h[x][k]; p.push_back(e);
			x ^= A[e] ^ B[e];
		}
		for (int e : p) h[A[e]][col[e]] = h[B[e]][col[e]] = -1;
		for (int e : p)
			col[e] ^= c ^ d, h[A[e]][col[e]] = h[B[e]][col[e]] = e;
		col[i] = c, h[u][c] = h[v][c] = i;
	}
	return col;
}
