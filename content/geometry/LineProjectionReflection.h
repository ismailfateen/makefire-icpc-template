/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-10-29
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Projects point p onto the infinite line through a and b
 *  ($a \neq b$). Set refl=true to get the reflection of p across that line
 *  instead. The wrong point will be returned if P is an integer point and the
 *  desired point doesn't have integer coordinates (use Point<double>).
 *  Products of three coordinates are used in intermediate steps so watch out
 *  for overflow.
 * Usage: P q = lineProj(a, b, p), r = lineProj(a, b, p, true);
 * Status: stress-tested
 */
#pragma once

#include "Point.h"

template<class P>
P lineProj(P a, P b, P p, bool refl=false) {
	P v = b - a;
	return p - v.perp()*(1+refl)*v.cross(p-a)/v.dist2();
}
