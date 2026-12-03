/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: broken profile DP (folklore)
 * Description: Counts domino (1x2) tilings mod $10^9+7$ of an
 *  n x m grid, g[i][j] = '\#' blocked, '.' free (blocked cells stay
 *  empty, every free cell is covered). Cells are processed row-major;
 *  bit j of the mask = "cell in column j of the frontier is already
 *  covered" (columns $< j$: next row, $\ge j$: current row).
 *  Transpose first so that m $\le$ 14 or so. Empty grid gives 1.
 * Usage: vector<string> g = {"..", ".\#", ".."}; ll w = tilings(g);
 * Time: $O(n m 2^m)$
 * Status: stress-tested vs backtracking (2e4 grids up to 6x6, 1 x m,
 *  all blocked, odd area); 8x8 = 12988816; n=1000,m=12 in 0.03s
 */
#pragma once

ll tilings(const vector<string>& g) {
	const ll mod = 1e9 + 7;
	int n = sz(g), m = n ? sz(g[0]) : 0;
	vector<ll> d(1 << m), e;
	d[0] = 1;
	rep(i,0,n) rep(j,0,m) {
		e.assign(1 << m, 0);
		int b = 1 << j;
		auto add = [&](int s, ll x) { e[s] = (e[s] + x) % mod; };
		rep(s,0,1 << m) if (ll x = d[s]) {
			if (s & b || g[i][j] == '#') { add(s & ~b, x); continue; }
			if (i + 1 < n && g[i+1][j] == '.') add(s | b, x);
			if (j + 1 < m && !(s & b << 1) && g[i][j+1] == '.')
				add(s | b << 1, x);
		}
		swap(d, e);
	}
	return d[0];
}
