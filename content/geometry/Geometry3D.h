/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: Basic 3D primitives on Point3D<double>.
 *  Plane = points x with n.dot(x) == d ($n$ need not be unit).
 *  plane(a, b, c): normal $(b-a)\times(c-a)$, points to the side from
 *  which a, b, c look ccw; collinear points give n = 0 (check n.dist2()).
 *  planeDist(pl, x): signed distance, $>0$ on the side n points to.
 *  planeProj(pl, x): orthogonal projection of x onto the plane.
 *  linePlane(pl, a, b): line through a, b (a != b) vs plane: \{1, point\},
 *  \{0, \_\} parallel, \{-1, \_\} line lies in the plane.
 *  lineDist3(a, b, p): distance from p to the line a-b (a == b ok).
 *  segDist3(s, e, p): distance from p to segment s-e (s == e ok).
 *  lineLineDist(a, b, c, d): distance between lines a-b and c-d (skew or
 *  parallel/identical; a != b, c != d).
 *  segSegDist3(a, b, c, d): distance between closed segments ($\approx 0$
 *  if they touch/cross, also at tiny angles; zero-length ok).
 *  Parallel = sine of the angle $\le$ 1e-9 (relative), so lineLineDist
 *  can be off by $10^{-9}|c-a|$ for nearly parallel lines; the in-plane
 *  test of linePlane uses absolute eps 1e-9 on the distance of a.
 * Usage: Plane pl = plane(a, b, c); double h = planeDist(pl, p);
 *  auto [t, q] = linePlane(pl, s, e); // t == 1: q is the hit point
 * Time: O(1)
 * Status: 1e6 random+degenerate cases each (collinear, zero-length,
 *  parallel, overlapping, crossing at tiny angles) vs ternary and
 *  nested-ternary brute, dense grid, projection/det identities;
 *  rel err $<10^{-10}$
 */
#pragma once

#include "Point3D.h"

typedef Point3D<double> P3;
struct Plane { P3 n; double d; };
Plane plane(P3 a, P3 b, P3 c) {
	P3 n = (b - a).cross(c - a); return {n, n.dot(a)}; }
double planeDist(Plane p, P3 x) {
	return (p.n.dot(x) - p.d) / p.n.dist(); }
P3 planeProj(Plane p, P3 x) {
	return x - p.n * ((p.n.dot(x) - p.d) / p.n.dist2()); }
pair<int, P3> linePlane(Plane p, P3 a, P3 b) {
	double den = p.n.dot(b - a), num = p.d - p.n.dot(a);
	if (abs(den) <= 1e-9 * p.n.dist() * (b - a).dist())
		return {abs(planeDist(p, a)) < 1e-9 ? -1 : 0, P3()};
	return {1, a + (b - a) * (num / den)};
}
double lineDist3(P3 a, P3 b, P3 p) {
	if (a == b) return (p - a).dist();
	return (b - a).cross(p - a).dist() / (b - a).dist();
}
double segDist3(P3 s, P3 e, P3 p) {
	double d = (e - s).dist2(), t = d ? (p - s).dot(e - s) / d : 0;
	return (s + (e - s) * clamp(t, 0., 1.) - p).dist();
}
double lineLineDist(P3 a, P3 b, P3 c, P3 d) {
	P3 u = b - a, v = d - c, n = u.cross(v);
	if (n.dist() <= 1e-9 * u.dist() * v.dist())
		return lineDist3(a, b, c); // parallel
	// = |n.(c-a)|/|n|; this form is stabler for small angles
	P3 q = a + u * ((c - a).cross(v).dot(n) / n.dist2());
	return lineDist3(c, d, q); // q = closest point on line ab
}
double segSegDist3(P3 a, P3 b, P3 c, P3 d) {
	double r = min({segDist3(a, b, c), segDist3(a, b, d),
		segDist3(c, d, a), segDist3(c, d, b)});
	P3 u = b - a, v = d - c, w = c - a, n = u.cross(v);
	double N = n.dist2();
	if (N > 0) // closest point of line ab to line cd, clamped
		r = min(r, segDist3(c, d,
			a + u * clamp(w.cross(v).dot(n) / N, 0., 1.)));
	return r;
}
