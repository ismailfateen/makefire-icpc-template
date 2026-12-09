/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (2D sparse table)
 * Description: Static 2D range min. g is an $n \times m$ grid (rows of
 *  equal length, may be empty). query(r1, c1, r2, c2) returns the min of
 *  g[i][j] over rows $r1 \le i < r2$, cols $c1 \le j < c2$: 0-indexed,
 *  \textbf{half-open}, needs $r1 < r2$, $c1 < c2$. For max/gcd/and/or
 *  (any idempotent op) change f. Memory: $n m \lceil\log n\rceil
 *  \lceil\log m\rceil$ T's (500x500 int: 81 MB).
 *  \textbf{Use for} static grid with many rectangle min/max queries, O(1) each.
 * Usage: RMQ2D<int> t(g); int m = t.query(r, c, r + h, c + w);
 * Time: $O(nm \log n \log m)$ build, $O(1)$ query
 * Status: stress-tested vs brute (min and max, 2e4 grids incl. 1x1,
 *  1xM, Nx1, all-equal); 500x500 build + 1e7 random queries 0.5s
 */
#pragma once

template<class T> struct RMQ2D {
	int n, m, LN, LM; vector<T> t;
	static T f(T a, T b) { return min(a, b); }
	T& at(int a, int b, int i, int j) {
		return t[((size_t)(a * LM + b) * n + i) * m + j];
	}
	RMQ2D(const vector<vector<T>>& g) : n(sz(g)), m(n ? sz(g[0]) : 0) {
		LN = __lg(max(n, 1)) + 1, LM = __lg(max(m, 1)) + 1;
		t.resize((size_t)LN * LM * n * m);
		rep(a,0,LN) rep(b,0,LM) rep(i,0,n-(1<<a)+1) rep(j,0,m-(1<<b)+1) {
			int p = 1 << a >> 1, q = 1 << b >> 1;
			at(a, b, i, j) = a ? f(at(a-1, b, i, j), at(a-1, b, i+p, j))
				: b ? f(at(0, b-1, i, j), at(0, b-1, i, j+q)) : g[i][j];
		}
	}
	T query(int r1, int c1, int r2, int c2) {
		int a = __lg(r2 - r1), b = __lg(c2 - c1);
		r2 -= 1 << a, c2 -= 1 << b;
		return f(f(at(a, b, r1, c1), at(a, b, r2, c1)),
				f(at(a, b, r1, c2), at(a, b, r2, c2)));
	}
};
