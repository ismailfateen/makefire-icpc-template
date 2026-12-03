/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Returns true iff p lies on the closed segment from s to e
 *  (endpoints included; s == e allowed). Exact for Point<ll>.
 *  Use \texttt{(segDist(s,e,p)<=epsilon)} instead when using Point<double>.
 * Usage: bool on = onSegment(P(0, 0), P(4, 2), P(2, 1)); // true
 * Status: exhaustive vs lattice brute on [-3,3]$^6$ (incl. s == e),
 *  1.5e6 cases with $|coords| \le 10^9$ vs \_\_int128 check
 */
#pragma once

#include "Point.h"

template<class P> bool onSegment(P s, P e, P p) {
	return p.cross(s, e) == 0 && (s - p).dot(e - p) <= 0;
}
