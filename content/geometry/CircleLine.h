/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-10-29
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Intersection of circle (c, r) with the infinite line through a and b
 *  ($a \neq b$). Returns 0, 1 or 2 points; two points come in the order a$\to$b.
 *  P is intended to be Point<double>. The 1-point (tangent) case needs h2 == 0
 *  exactly, so with rounding a tangent may give 0 or 2 very close points.
 * Usage: vector<P> v = circleLine(c, r, a, b);
 * Status: unit tested
 */

#pragma once

#include "Point.h"

template<class P>
vector<P> circleLine(P c, double r, P a, P b) {
	P ab = b - a, p = a + ab * (c-a).dot(ab) / ab.dist2();
	double s = a.cross(b, c), h2 = r*r - s*s / ab.dist2();
	if (h2 < 0) return {};
	if (h2 == 0) return {p};
	P h = ab.unit() * sqrt(h2);
	return {p - h, p + h};
}
