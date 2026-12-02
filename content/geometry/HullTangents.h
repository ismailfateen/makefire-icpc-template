/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: binary search of LineHullIntersection.h's extrVertex, angular order
 * Description: Tangents from a point p strictly outside a convex polygon
 *  (ccw, no collinear points, $n \ge 3$). Returns \{i, j\}: the whole polygon is
 *  on or to the right of the ray p$\to$poly[i] and on or to the left of
 *  p$\to$poly[j]. If p is collinear with an edge, either endpoint may be returned.
 * Usage: auto [i, j] = hullTangents(hull, P(10, 10));
 * Time: O(\log n)
 * Status: stress-tested against brute force
 */
#pragma once

#include "Point.h"

template<class P>
array<int, 2> hullTangents(vector<P>& poly, P p) {
	int n = sz(poly);
	array<int, 2> res;
	for (int s : {1, -1}) {
		auto cmp = [&](int i, int j) {
			return s * sgn(p.cross(poly[i % n], poly[j % n])); };
		auto extr = [&](int i) {
			return cmp(i + 1, i) >= 0 && cmp(i, i - 1 + n) < 0; };
		int lo = 0, hi = n, &r = res[s < 0];
		if (extr(0)) { r = 0; continue; }
		while (lo + 1 < hi) {
			int m = (lo + hi) / 2;
			if (extr(m)) { lo = m; break; }
			int ls = cmp(lo + 1, lo), ms = cmp(m + 1, m);
			bool up = ls < ms || (ls == ms && ls == cmp(lo, m));
			(up ? hi : lo) = m;
		}
		r = lo;
	}
	return res;
}
