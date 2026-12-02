/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (Toussaint's rotating calipers), as in RotatingCalipers.h
 * Description: Corners (ccw, as Point<double>) of the minimum-area enclosing
 *  rectangle of a convex hull h (ccw, no collinear points, $n \ge 2$, e.g. from
 *  convexHull), or of the minimum-perimeter one if per = 1.
 *  An optimal rectangle has a side flush with a hull edge.
 * Usage: auto r = minRect(convexHull(pts)); // r[0..3]
 * Time: O(n)
 * Status: stress-tested against O(n^2) brute force
 */
#pragma once

#include "Point.h"

template<class P>
array<Point<double>, 4> minRect(vector<P> h, bool per = 0) {
	typedef Point<double> D;
	int n = sz(h), j = 1, k = 1, m = 0;
	double best = 1e300; array<D, 4> r;
	auto nx = [&](int x) { return (x + 1) % n; };
	rep(i,0,n) {
		P d = h[nx(i)] - h[i];
		auto cr = [&](int x) { return d.cross(h[x] - h[i]); };
		auto dt = [&](int x) { return d.dot(h[x] - h[i]); };
		while (cr(nx(j)) > cr(j)) j = nx(j);
		while (dt(nx(k)) > dt(k)) k = nx(k);
		if (!i) m = k;
		while (dt(nx(m)) <= dt(m)) m = nx(m);
		double L = d.dist(), H = cr(j) / L, a = dt(m) / L,
			b = dt(k) / L, v = per ? H + b - a : H * (b - a);
		if (v < best) {
			D u = D(d.x, d.y) / L, o(h[i].x, h[i].y);
			D p = o + u * a, q = o + u * b, w = u.perp() * H;
			best = v, r = {p, q, q + w, p + w};
		}
	}
	return r;
}
