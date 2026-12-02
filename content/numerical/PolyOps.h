/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: cp-algorithms, Newton iteration on formal power series
 * Description: Formal power series modulo the NTT prime 998244353.
 *  Coefficients are vl, index i is the coefficient of $x^i$, all inputs in [0, mod).
 *  polyInv(a,n), polyLog(a,n), polyExp(a,n), polySqrt(a,n), polyPow(a,e,n)
 *  return the first n coefficients of $1/a$, $\ln a$, $e^a$, $\sqrt a$, $a^e$.
 *  polyInv needs $a_0 \neq 0$; polyLog and polySqrt need $a_0 = 1$;
 *  polyExp needs $a_0 = 0$; polyPow takes any a and $e \ge 0$ ($0^0 = 1$), $n \le$ mod.
 *  polyDiv(a,b) returns $(q, r)$ with $a = qb + r$, $|q| = \max(0, |a|-|b|+1)$,
 *  $|r| = \min(|a|, |b|-1)$ (sizes, not trimmed); needs b.back() $\neq 0$.
 * Usage: vl e = polyExp({0, 1}, 5); // 1, 1, 1/2, 1/6, 1/24
 * Time: O(n \log n); polyPow and polyExp have a larger constant.
 * Status: stress-tested against brute force
 */
#pragma once

#include "NumberTheoreticTransform.h"

vl polyInv(const vl& a, int n) {
	vl r{modpow(a[0], mod - 2)};
	for (int m = 1; m < n;) {
		m *= 2;
		vl f(a.begin(), a.begin() + min(sz(a), m)), c = conv(f, r);
		c.resize(m);
		for (ll& x : c) x = x ? mod - x : 0;
		c[0] = (c[0] + 2) % mod;
		r = conv(r, c), r.resize(m);
	}
	r.resize(n); return r;
}
vl polyLog(const vl& a, int n) {
	vl d(sz(a) - 1), r(n);
	rep(i,1,sz(a)) d[i - 1] = a[i] * i % mod;
	d = conv(d, polyInv(a, n)), d.resize(n);
	rep(i,1,n) r[i] = d[i - 1] * modpow(i, mod - 2) % mod;
	return r;
}
vl polyExp(const vl& a, int n) {
	vl r{1};
	for (int m = 1; m < n;) {
		m *= 2;
		vl d = polyLog(r, m);
		rep(i,0,m) d[i] = (i < sz(a) ? a[i] : 0) - d[i] + mod;
		d[0]++;
		for (ll& x : d) x %= mod;
		r = conv(r, d), r.resize(m);
	}
	r.resize(n); return r;
}
vl polySqrt(const vl& a, int n) {
	vl l = polyLog(a, n);
	for (ll& x : l) x = x * ((mod + 1) / 2) % mod;
	return polyExp(l, n);
}
vl polyPow(const vl& a, ll e, int n) {
	vl r(n);
	int k = 0;
	while (k < sz(a) && !a[k]) k++;
	if (!e) { if (n) r[0] = 1; return r; }
	if (k == sz(a) || (k && e > (n - 1) / k)) return r;
	int s = int(k * e), m = n - s;
	ll c = a[k], ic = modpow(c, mod - 2);
	vl b(a.begin() + k, a.end());
	for (ll& x : b) x = x * ic % mod;
	b = polyLog(b, m);
	for (ll& x : b) x = x * (e % mod) % mod;
	b = polyExp(b, m), c = modpow(c, e);
	rep(i,0,m) r[s + i] = b[i] * c % mod;
	return r;
}
pair<vl, vl> polyDiv(const vl& a, const vl& b) {
	int n = sz(a), m = sz(b);
	if (n < m) return {{}, a};
	if (min(m, n - m) < 64) {
		vl r(a), q(n - m + 1);
		ll ib = modpow(b.back(), mod - 2);
		for (int i = n - m; i >= 0; i--) {
			ll c = q[i] = r[i + m - 1] * ib % mod;
			rep(j,0,m) r[i+j] = (r[i+j] + (mod - c) * b[j]) % mod;
		}
		r.resize(m - 1); return {q, r};
	}
	vl ra(a.rbegin(), a.rbegin() + n - m + 1);
	vl q = conv(ra, polyInv(vl(b.rbegin(), b.rend()), n-m+1));
	q.resize(n - m + 1), reverse(all(q));
	vl p = conv(q, b), r(m - 1);
	rep(i,0,m - 1) r[i] = (a[i] - p[i] + mod) % mod;
	return {q, r};
}
