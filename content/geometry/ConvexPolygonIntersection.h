/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (edges of both polygons as half-planes)
 * Description: Intersection of two convex polygons a, b (ccw, $\ge 3$ vertices,
 *  collinear points allowed). Returns the ccw intersection polygon, or empty if
 *  it has zero area (touching may also give a degenerate polygon).
 *  B is passed to halfPlaneIntersection and must exceed all coordinates.
 * Usage: vector<P> c = convexInter(a, b); double ar = polygonArea2(c) / 2;
 * Time: O((n + m) \log (n + m))
 * Status: stress-tested against repeated polygonCut
 */
#pragma once

#include "HalfPlane.h"

vector<P> convexInter(vector<P>& a, vector<P>& b,
		double B = 1e6) {
	vector<Ln> h;
	for (auto* p : {&a, &b}) rep(i,0,sz(*p))
		h.push_back({(*p)[i], (*p)[(i + 1) % sz(*p)]});
	return halfPlaneIntersection(h, B);
}
