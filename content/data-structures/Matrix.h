/**
 * Author: Ulf Lundstrom
 * Date: 2026-12-03
 * License: CC0
 * Source: My head
 * Description: Fixed-size N x N matrix over T, d[i][j] = row i, column j,
 *  zero-initialized. A * B, A * vector (column vector), A \^{} p for $p \ge 0$
 *  (binary exponentiation, $O(N^3 \log p)$). Optional Md $> 0$: both
 *  operator* reduce mod Md (T = ll, entries must be in $[0, Md)$,
 *  $Md < 2^{31}$; results stay in $[0, Md)$). Md = 0: no reduction
 *  (works for double).
 *  \textbf{Use for} linear recurrences and fixed-transition DP with n up to $10^{18}$,
 *  counting walks of length k.
 * Usage: Matrix<ll, 2, 1000000007> F; F.d = {{{{1,1}}, {{1,0}}}};
 *  ll fib = (F^n).d[0][1]; // n-th Fibonacci mod p, fib(0) = 0
 *  array<ll, 2> v = (F^n) * array<ll, 2>{1, 0};
 * Status: stress-tested vs naive products (p<=200, Md in {0,1,2,7,1e9+7});
 *  Fibonacci incl. F(1e18); double compiles; N=100, p=1e18 in 0.1s
 */
#pragma once

template<class T, int N, ll Md = 0> struct Matrix {
	typedef Matrix M;
	array<array<T, N>, N> d{};
	static T md(T x) {
		if constexpr (Md) x %= Md;
		return x;
	}
	M operator*(const M& m) const {
		M a;
		rep(i,0,N) rep(j,0,N) rep(k,0,N)
			a.d[i][k] = md(a.d[i][k] + d[i][j] * m.d[j][k]);
		return a;
	}
	array<T, N> operator*(const array<T, N>& vec) const {
		array<T, N> ret{};
		rep(i,0,N) rep(j,0,N)
			ret[i] = md(ret[i] + d[i][j] * vec[j]);
		return ret;
	}
	M operator^(ll p) const {
		assert(p >= 0);
		M a, b(*this);
		rep(i,0,N) a.d[i][i] = md(1);
		while (p) {
			if (p&1) a = a*b;
			b = b*b;
			p >>= 1;
		}
		return a;
	}
};
