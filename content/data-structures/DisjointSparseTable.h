/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (disjoint sparse table)
 * Description: Static range queries in O(1) for ANY associative op f
 *  (need not be idempotent or commutative, e.g. sum, product mod p,
 *  matrix product, affine composition). query(l, r) returns
 *  f(a[l], ..., a[r-1]) for half-open [l, r), 0-indexed, needs l < r.
 *  \textbf{Use for} many static range queries with a non-idempotent op (product mod p,
 *  matrix or affine composition) when a log per query is too slow. For min/max/gcd
 *  RMQ.h is simpler.
 * Usage: auto f = [](ll x, ll y) { return x * y \% mod; };
 *  DisjointST<ll, decltype(f)> d(a, f); d.query(2, 5);
 * Time: O(N \log N) build, O(1) query
 * Status: stress-tested against brute force
 */
#pragma once

template<class T, class F> struct DisjointST {
	vector<vector<T>> t; F f;
	DisjointST(const vector<T>& a, F f) : f(f) {
		int n = sz(a), h = 1;
		while ((1 << h) < n) h++;
		t.assign(h, a);
		rep(k,1,h) for (int m = 1 << k; m < n; m += 2 << k) {
			for (int i = m - 2; i >= m - (1 << k); i--)
				t[k][i] = f(a[i], t[k][i + 1]);
			for (int i = m + 1; i < min(n, m + (1 << k)); i++)
				t[k][i] = f(t[k][i - 1], a[i]);
		}
	}
	T query(int l, int r) {
		if (--r == l) return t[0][l];
		int k = 31 - __builtin_clz(l ^ r);
		return f(t[k][l], t[k][r]);
	}
};
