/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: subproduct tree, cp-algorithms
 * Description: Subproduct tree over points x[0..n-1] mod 998244353.
 *  eval(f) returns f(x[i]) for all i (any polynomial f, any points).
 *  interp(y) returns the unique polynomial $p$ with $\deg p < n$ and
 *  p(x[i]) = y[i]; requires distinct x. All values in [0, mod).
 * Usage: PolyTree T(x); vl y = T.eval(f); vl g = T.interp(y);
 * Time: O(n \log^2 n + |f| \log |f|)
 * Status: stress-tested against brute force
 */
#pragma once

#include "PolyOps.h"

struct PolyTree {
	int n; vector<vl> t;
	PolyTree(const vl& x) : n(sz(x)), t(2 * n) {
		rep(i,0,n) t[n + i] = {(mod - x[i]) % mod, 1};
		for (int i = n - 1; i > 0; i--)
			t[i] = conv(t[2 * i], t[2 * i + 1]);
	}
	vl eval(const vl& f) {
		if (!n) return {};
		vector<vl> r(2 * n);
		r[1] = polyDiv(f, t[1]).second;
		rep(i,2,2 * n) r[i] = polyDiv(r[i / 2], t[i]).second;
		vl y(n);
		rep(i,0,n) if (sz(r[n + i])) y[i] = r[n + i][0];
		return y;
	}
	vl interp(const vl& y) {
		if (!n) return {};
		vl d(n);
		rep(i,1,n + 1) d[i - 1] = t[1][i] * i % mod;
		d = eval(d);
		vector<vl> v(2 * n);
		rep(i,0,n) v[n + i] = {y[i] * modpow(d[i], mod - 2) % mod};
		for (int i = n - 1; i > 0; i--) {
			v[i] = conv(v[2 * i], t[2 * i + 1]);
			vl b = conv(v[2 * i + 1], t[2 * i]);
			rep(j,0,sz(b)) v[i][j] = (v[i][j] + b[j]) % mod;
		}
		v[1].resize(n); return v[1];
	}
};
