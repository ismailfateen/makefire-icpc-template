/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: ranked zeta transform (Bjorklund, Husfeldt, Kaski, Koivisto)
 * Description: Given a, b of equal size $N = 2^n$ (values in [0, p)), returns
 *  $c[S] = \sum_{T \subseteq S} a[T] \cdot b[S \setminus T]$ mod p, i.e. the sum
 *  over disjoint pairs $T \cup U = S$. Requires $p < 2^{31}$.
 * Usage: vector<ll> c = subsetConv(a, b, 998244353);
 * Time: O(2^n n^2), $\approx$ 1 s and 180 MB for n = 20
 * Status: stress-tested against brute force
 */
#pragma once

vector<ll> subsetConv(const vector<ll>& a, const vector<ll>& b,
		ll p) {
	int N = sz(a), n = __builtin_ctz(N), K = n + 1;
	vector<unsigned> A(N * K), B(N * K);
	vector<ll> t(K), c(N);
	rep(s,0,N) {
		int k = __builtin_popcount(s);
		A[s * K + k] = unsigned(a[s]);
		B[s * K + k] = unsigned(b[s]);
	}
	auto zeta = [&](vector<unsigned>& f, bool inv) {
		rep(i,0,n) rep(s,0,N) if (s >> i & 1) rep(k,0,K) {
			unsigned &x = f[s * K + k], y = f[(s ^ 1 << i) * K + k];
			ll v = x + (inv ? p - y : y);
			x = unsigned(v >= p ? v - p : v);
		}
	};
	zeta(A, 0), zeta(B, 0);
	rep(s,0,N) {
		unsigned *x = &A[s * K], *y = &B[s * K];
		rep(k,0,K) {
			t[k] = 0;
			rep(i,0,k + 1) t[k] = (t[k] + (ll)x[i] * y[k - i]) % p;
		}
		rep(k,0,K) x[k] = unsigned(t[k]);
	}
	zeta(A, 1);
	rep(s,0,N) c[s] = A[s * K + __builtin_popcount(s)];
	return c;
}
