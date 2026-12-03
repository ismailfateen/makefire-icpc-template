/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (ear clipping)
 * Description: Triangulates a simple polygon p (Point<ll>, $n \ge 3$,
 *  either orientation, no repeated vertices, collinear vertices ok,
 *  nonzero area). Returns triangles as index triples into p, each
 *  CCW with positive area, partitioning the polygon. Vertices with a
 *  straight angle are dropped (they may lie on triangle edges), so
 *  there are n - 2 - (number dropped) triangles; vertices can also
 *  become straight during clipping. Loops forever if not simple.
 * Usage: for (auto [a, b, c] : triangulate(p)) ...
 * Time: O(n^2)
 * Status: 22000 random simple polygons (star-shaped and 2-opt
 *  untangled, up to 40 corners + collinear points on edges, both
 *  orientations): all triangles positive, exact area sum, 200
 *  sample points each covered by exactly [inside] triangles;
 *  comb n = 1e4 (5e3 reflex, 2e3 collinear) 0.3s
 */
#pragma once

#include "Point.h"

typedef Point<ll> P;
vector<array<int, 3>> triangulate(const vector<P>& p) {
	int n = sz(p), s = 1; vi L(n), R(n), ear(n);
	ll A = 0;
	rep(i,0,n) A += p[i].cross(p[(i+1) % n]);
	if (A < 0) s = -1;
	rep(i,0,n) L[i] = (i + n - 1) % n, R[i] = (i + 1) % n;
	auto cr = [&](int a, int b, int c) {
		return s * sgn(p[a].cross(p[b], p[c])); };
	auto isEar = [&](int i) {
		int a = L[i], b = R[i], c = cr(a, i, b);
		if (c <= 0) return c == 0;
		for (int j = R[b]; j != a; j = R[j])
			if (cr(a, i, j) >= 0 && cr(i, b, j) >= 0 &&
					cr(b, a, j) >= 0) return false;
		return true;
	};
	rep(i,0,n) ear[i] = isEar(i);
	vector<array<int, 3>> r;
	for (int m = n, i = 0; m >= 3; m--) {
		while (!ear[i]) i = R[i];
		int a = L[i], b = R[i];
		if (cr(a, i, b)) r.push_back(s > 0 ? array<int, 3>{a, i, b}
			: array<int, 3>{b, i, a});
		R[a] = b, L[b] = a;
		if (m > 3) ear[a] = isEar(a), ear[b] = isEar(b);
		i = a;
	}
	return r;
}
