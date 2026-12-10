/**
 * Author: Make Fire
 * Date: 2026-12-09
 * License: CC0
 * Source: folklore (segment tree of segment trees, bottom-up)
 * Description: Dense 2D segment tree on an $n \times m$ grid: point \textbf{assign},
 *  rectangle query on \textbf{half-open} $[x_1, x_2) \times [y_1, y_2)$. Default is min;
 *  for max/sum/gcd change f and unit (any associative + commutative f works, since
 *  nodes are recomputed, not incremented). Memory $4nm$ values: fine up to about
 *  $n m \le 4 \cdot 10^6$ with ll. Huge sparse coordinates: OfflineSeg2D.h.
 *  \textbf{Use for} ``2D segment tree'': rectangle min/max/sum/gcd queries with point
 *  updates on a dense grid (up to about 2000 x 2000). Big sparse coordinates:
 *  OfflineSeg2D.h, SparseSeg2D.h (online), FenwickTree2d.h (sums). Static grid: SparseTable2D.h (min/max, O(1)) or SubMatrix.h (sums).
 * Usage: Seg2D st(n, m); st.upd(x, y, v); // a[x][y] = v
 *  ll mn = st.query(x1, x2, y1, y2); // min over x1<=x<x2, y1<=y<y2 (unit if empty)
 * Time: O(\log n \log m) per operation
 * Status: stress-tested vs brute force (min and sum, grids 1x1..9x9 incl. 1xN/Nx1,
 *  empty rectangles); 1000x1000 grid, 2e5 updates + 2e5 queries in about 0.2s (O2), 35MB
 */
#pragma once

struct Seg2D {
	typedef ll T;
	static constexpr T unit = LLONG_MAX;
	T f(T a, T b) { return min(a, b); }
	int n, m; vector<vector<T>> t;
	Seg2D(int n, int m) : n(n), m(m), t(2 * n, vector<T>(2 * m, unit)) {}
	void upd(int x, int y, T v) {
		x += n, y += m;
		t[x][y] = v;
		for (int j = y / 2; j; j /= 2) t[x][j] = f(t[x][2 * j], t[x][2 * j + 1]);
		for (x /= 2; x; x /= 2)
			for (int j = y; j; j /= 2) t[x][j] = f(t[2 * x][j], t[2 * x + 1][j]);
	}
	T row(int x, int l, int r) { // node x, columns [l, r)
		T a = unit, b = unit;
		for (l += m, r += m; l < r; l /= 2, r /= 2) {
			if (l % 2) a = f(a, t[x][l++]);
			if (r % 2) b = f(t[x][--r], b);
		}
		return f(a, b);
	}
	T query(int x1, int x2, int y1, int y2) {
		T a = unit, b = unit;
		for (x1 += n, x2 += n; x1 < x2; x1 /= 2, x2 /= 2) {
			if (x1 % 2) a = f(a, row(x1++, y1, y2));
			if (x2 % 2) b = f(row(--x2, y1, y2), b);
		}
		return f(a, b);
	}
};
