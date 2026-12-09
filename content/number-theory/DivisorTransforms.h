/**
 * Author: Make Fire
 * Date: 2026-12-09
 * License: CC0
 * Source: folklore (Dirichlet prefix sums over primes)
 * Description: Zeta / Mobius transforms over divisibility on indices $1..n$
 *  (n = sz(f) - 1, f[0] is ignored). divSum: $f[m] \gets \sum_{d \mid m} f[d]$;
 *  mulSum: $f[d] \gets \sum_{d \mid m \le n} f[m]$; inv=1 undoes each
 *  (Mobius inversion). gcdConv: $c_k = \sum_{\gcd(i,j)=k} a_i b_j$;
 *  lcmConv: $c_k = \sum_{\mathrm{lcm}(i,j)=k} a_i b_j$ (pairs with lcm $> n$
 *  dropped); a, b same size. T = ll or a mod type (needs + - *).
 *  Pairs with gcd exactly k: c[x] = count of value x, gcdConv(c, c)
 *  (ordered pairs, i = j included). Coprime subsets etc.: mulSum, apply
 *  any per-d formula g(cnt[d]), then mulSum(inv) gives "gcd exactly d".
 * Usage: vector<ll> c(n + 1); ... auto g = gcdConv(c, c); // g[1] = coprime pairs
 * Time: O(n \log \log n) per transform. n = 1e7: 0.15 s each.
 * Status: stress-tested vs O(n^2)/divisor brute force (n = 0..80, ll and
 *  mod p), round trips; coprime pairs in $[1,n]^2$ = $2\Phi(n)-1$ via
 *  independent totient sieve (n = 1e6); n = 1e7 timing
 */
#pragma once

template<class T> void divSum(vector<T>& f, bool inv = 0) {
	int n = sz(f) - 1; vector<bool> comp(max(n + 1, 2));
	rep(p,2,n + 1) if (!comp[p]) {
		for (int j = 2 * p; j <= n; j += p) comp[j] = 1;
		if (!inv) for (int i = 1; i <= n / p; i++) f[i*p] = f[i*p] + f[i];
		else for (int i = n / p; i >= 1; i--) f[i*p] = f[i*p] - f[i];
	}
}
template<class T> void mulSum(vector<T>& f, bool inv = 0) {
	int n = sz(f) - 1; vector<bool> comp(max(n + 1, 2));
	rep(p,2,n + 1) if (!comp[p]) {
		for (int j = 2 * p; j <= n; j += p) comp[j] = 1;
		if (!inv) for (int i = n / p; i >= 1; i--) f[i] = f[i] + f[i*p];
		else for (int i = 1; i <= n / p; i++) f[i] = f[i] - f[i*p];
	}
}
template<class T> vector<T> gcdConv(vector<T> a, vector<T> b) {
	mulSum(a), mulSum(b);
	rep(i,0,sz(a)) a[i] = a[i] * b[i];
	mulSum(a, 1); return a;
}
template<class T> vector<T> lcmConv(vector<T> a, vector<T> b) {
	divSum(a), divSum(b);
	rep(i,0,sz(a)) a[i] = a[i] * b[i];
	divSum(a, 1); return a;
}
