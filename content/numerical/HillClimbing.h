/**
 * Author: Simon Lindholm
 * Date: 2015-02-04
 * License: CC0
 * Source: Johan Sannemo
 * Description: Poor man's 2D minimization. From start, repeatedly moves to the
 *  best of the 8 neighbours at distance jmp, halving jmp from 1e9 to 1e-20.
 *  Returns (min value found, its point). Reliable only for unimodal f; otherwise
 *  restart from several points. P = array<double,2> clashes with geometry's P.
 * Usage: auto [v, p] = hillClimb({0, 0}, [\&](P q) { return f(q[0], q[1]); });
 * Time: about $9 \cdot 10^4$ evaluations of f
 * Status: used with great success
 */
#pragma once

typedef array<double, 2> P;

template<class F> pair<double, P> hillClimb(P start, F f) {
	pair<double, P> cur(f(start), start);
	for (double jmp = 1e9; jmp > 1e-20; jmp /= 2) {
		rep(j,0,100) rep(dx,-1,2) rep(dy,-1,2) {
			P p = cur.second;
			p[0] += dx*jmp;
			p[1] += dy*jmp;
			cur = min(cur, make_pair(f(p), p));
		}
	}
	return cur;
}
