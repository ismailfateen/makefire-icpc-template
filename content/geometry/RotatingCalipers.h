/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore (Toussaint's rotating calipers)
 * Description: For a convex hull h (ccw, no collinear points, e.g. from
 *  convexHull; Point<ll>) returns \{minimum width, minimum area enclosing
 *  rectangle, minimum perimeter enclosing rectangle\}. Uses that an optimal
 *  rectangle/strip has a side flush with a hull edge. Returns all zeros for a
 *  hull of fewer than 3 points (for a segment the true min perimeter is
 *  2*length, handle separately if needed). For max distance use HullDiameter.h.
 * Usage: array<double,3> r = calipers(convexHull(pts)); // width, area, perimeter
 * Time: O(n)
 * Status: stress-tested against O(n^2) brute force and angle sampling
 */
#pragma once

#include "Point.h"

typedef Point<ll> P;
array<double, 3> calipers(vector<P> h) {
	int n = sz(h), j = 1, k = 1, m = 0;
	if (n < 3) return {0, 0, 0};
	array<double, 3> r{1e300, 1e300, 1e300};
	auto nx = [&](int x) { return (x + 1) % n; };
	rep(i,0,n) {
		P d = h[nx(i)] - h[i];
		auto cr = [&](int x) { return d.cross(h[x] - h[i]); };
		auto dt = [&](int x) { return d.dot(h[x] - h[i]); };
		while (cr(nx(j)) > cr(j)) j = nx(j);
		while (dt(nx(k)) > dt(k)) k = nx(k);
		if (!i) m = k;
		while (dt(nx(m)) <= dt(m)) m = nx(m);
		double L = d.dist(), H = cr(j) / L, W = (dt(k) - dt(m)) / L;
		r = {min(r[0], H), min(r[1], H * W), min(r[2], 2 * (H + W))};
	}
	return r;
}
