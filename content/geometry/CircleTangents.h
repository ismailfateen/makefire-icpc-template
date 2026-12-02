/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-10-31
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Finds the external tangents of circles (c1, r1) and (c2, r2), or
 *  the internal ones if r2 is negated. P is intended to be Point<double>.
 *  Each tangent is a pair (.first, .second) = tangency points on circle 1 and 2.
 *  Returns 0 tangents if one circle contains the other (or overlaps it, in the
 *  internal case, or if the centers coincide); 1 if the circles touch (then
 *  .first == .second and the line is perpendicular to the center line); else 2.
 *  Tangents from a point to a circle: use the point as a circle with r2 = 0.
 * Usage: auto t = tangents(c1, r1, c2, -r2); // internal tangents
 * Status: tested
 */
#pragma once

#include "Point.h"

template<class P>
vector<pair<P, P>> tangents(P c1, double r1, P c2, double r2) {
	P d = c2 - c1;
	double dr = r1 - r2, d2 = d.dist2(), h2 = d2 - dr * dr;
	if (d2 == 0 || h2 < 0)  return {};
	vector<pair<P, P>> out;
	for (double sign : {-1, 1}) {
		P v = (d * dr + d.perp() * sqrt(h2) * sign) / d2;
		out.push_back({c1 + v * r1, c2 + v * r2});
	}
	if (h2 == 0) out.pop_back();
	return out;
}
