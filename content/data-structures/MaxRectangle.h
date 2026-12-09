/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (row heights + monotonic stack)
 * Description: g = $n \times m$ grid (vector<vi> or vector<string>,
 *  rows of equal length). A cell is "good" iff g[i][j] == one (pass
 *  '1' or '.' for strings; pass 0 to look for all-zeros).
 *  maxRect(g) = largest area of an all-good sub-rectangle (0 if none).
 *  countRect(g) = number of all-good sub-rectangles (\#(r1,r2,c1,c2)).
 *  h[j] = \#consecutive good cells ending at (i, j) going up.
 *  \textbf{Use for} largest / number of all-good sub-rectangles in a grid.
 * Usage: ll a = maxRect(grid, '.'), c = countRect(g01);
 * Time: $O(nm)$
 * Status: stress-tested vs $O(n^2m^2)$ brute (3e4 grids incl. empty,
 *  1xM, Nx1, all-good, all-bad, strings, one=0); both functions on
 *  two 2000x2000 grids 0.07s
 */
#pragma once

template<class G> ll maxRect(const G& g, int one = 1) {
	int m = sz(g) ? sz(g[0]) : 0; ll r = 0;
	vi h(m + 1);
	for (auto& row : g) {
		vi st;
		rep(j,0,m+1) {
			h[j] = j < m && row[j] == one ? h[j] + 1 : 0;
			while (sz(st) && h[st.back()] >= h[j]) {
				ll H = h[st.back()]; st.pop_back();
				r = max(r, H * (j - (sz(st) ? st.back() : -1) - 1));
			}
			st.push_back(j);
		}
	}
	return r;
}
template<class G> ll countRect(const G& g, int one = 1) {
	int m = sz(g) ? sz(g[0]) : 0; ll r = 0;
	vi h(m); vector<ll> c(m); // c[j] = # with bottom-right (i, j)
	for (auto& row : g) {
		vi st;
		rep(j,0,m) {
			h[j] = row[j] == one ? h[j] + 1 : 0;
			while (sz(st) && h[st.back()] >= h[j]) st.pop_back();
			int p = sz(st) ? st.back() : -1;
			r += c[j] = (p < 0 ? 0 : c[p]) + (ll)h[j] * (j - p);
			st.push_back(j);
		}
	}
	return r;
}
