/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore (Held-Karp)
 * Description: Min cost Hamiltonian path (any start, any end) over a complete
 *  directed graph w (w[i][j] = cost of edge i$\to$j, $n \ge 1$, 0-indexed). For
 *  missing edges use a big value like $10^{15}$ and check the result. With cyc=1:
 *  min cost tour starting and ending at vertex 0 (path returned without the
 *  closing 0). Returns \{cost, vertex order\}. d[m][i] = min cost of a path
 *  visiting exactly set m, ending at i. Memory is $2^n n$ (ll + int), so 12 bytes
 *  each: n = 20 uses 250MB, switch to int if needed.
 * Usage: auto [cost, path] = hamilton(w); auto [tour, ord] = hamilton(w, 1);
 * Time: O(2^n n^2)
 * Status: stress-tested against brute force
 */
#pragma once

pair<ll, vi> hamilton(vector<vector<ll>>& w, bool cyc = 0) {
	int n = sz(w), F = 1 << n; const ll INF = LLONG_MAX / 4;
	vector<vector<ll>> d(F, vector<ll>(n, INF));
	vector<vi> p(F, vi(n, -1));
	rep(i,0,cyc ? 1 : n) d[1 << i][i] = 0;
	rep(m,1,F) rep(i,0,n) if (d[m][i] < INF) rep(j,0,n) if (!(m >> j & 1)) {
		ll c = d[m][i] + w[i][j]; int M = m | 1 << j;
		if (c < d[M][j]) d[M][j] = c, p[M][j] = i;
	}
	ll best = INF; int e = 0;
	rep(i,0,n) {
		ll c = d[F-1][i] + (cyc ? w[i][0] : 0);
		if (c < best) best = c, e = i;
	}
	vi path;
	for (int m = F-1, i = e, q; i >= 0; m ^= 1 << i, i = q)
		path.push_back(i), q = p[m][i];
	reverse(all(path));
	return {best, path};
}
