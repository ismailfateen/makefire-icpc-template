/**
 * Author: Mattias de Zalenski
 * Date: 2002-11-04
 * Description: Magic formula for the signed volume of a closed polyhedron:
 *  p = vertices (Point3D), trilist = triangular faces with fields a, b, c
 *  (indices into p), e.g. from hull3d. Faces should point outwards (ccw seen
 *  from outside); then the volume is positive.
 * Usage: double V = signedPolyVolume(pts, hull3d(pts));
 * Time: O(F)
 * Status: tested
 */
#pragma once

template<class V, class L>
double signedPolyVolume(const V& p, const L& trilist) {
	double v = 0;
	for (auto i : trilist) v += p[i.a].cross(p[i.b]).dot(p[i.c]);
	return v / 6;
}
