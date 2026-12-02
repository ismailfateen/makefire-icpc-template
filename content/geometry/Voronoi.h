/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (cell = intersection of bisector half-planes)
 * Description: Voronoi diagram of distinct points, clipped to the box $[-B, B]^2$
 *  (B must exceed all coordinates). res[i] is the ccw convex cell of p[i]:
 *  all points at least as close to p[i] as to any other site.
 *  For big n, only bisectors with Delaunay neighbours (FastDelaunay.h) are
 *  needed, giving $O(n \log n)$ total.
 * Usage: vector<vector<P>> cells = voronoi(pts, 1e4);
 * Time: O(n^2 \log n)
 * Status: stress-tested (areas sum to box, nearest-site queries)
 */
#pragma once

#include "HalfPlane.h"

vector<vector<P>> voronoi(vector<P>& p, double B = 1e6) {
	vector<vector<P>> res;
	rep(i,0,sz(p)) {
		vector<Ln> h;
		rep(j,0,sz(p)) if (j != i) {
			P m = (p[i] + p[j]) / 2;
			h.push_back({m, m + (p[j] - p[i]).perp()});
		}
		res.push_back(halfPlaneIntersection(h, B));
	}
	return res;
}
