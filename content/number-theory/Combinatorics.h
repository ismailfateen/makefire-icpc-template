/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Factorials and inverse factorials mod a prime MOD, for $n < N$.
 *  fact[i] = i!, inv[i] = $(i!)^{-1}$ (inverse factorial, not inverse of i).
 *  C(n, k) is 0 when k < 0 or k > n. P(n, k) = n!/(n-k)!.
 *  Any n < 0 gives 0; n $\ge$ N reads out of bounds.
 *  Stars and bars: $x_1 + \dots + x_k = n$, $x_i \ge 0$: C(n+k-1, k-1).
 *  The Catalan number is $C(2n, n) / (n + 1)$. Derangements $D_n = (n-1)(D_{n-1} + D_{n-2})$.
 *  Lucas (p small): $\binom{n}{k} \equiv \prod \binom{n_i}{k_i}$ over base-p digits.
 * Usage: init(); C(n, k); P(n, k); // call init() once
 * Time: O(N) init (N = 2e6: 30 ms), O(1) per query
 * Status: C, P vs Pascal/products for all n < 2500, k in [-3, n+3];
 *  fact*inv = 1 for all i < N; n near N vs pw formula
 */
#pragma once

const ll MOD = 1e9 + 7;
const int N = 2e6 + 5;
ll fact[N], inv[N];
ll pw(ll b, ll e) {
	ll r = 1; b %= MOD;
	for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD;
	return r;
}
void init() {
	fact[0] = 1;
	rep(i,1,N) fact[i] = fact[i-1] * i % MOD;
	inv[N-1] = pw(fact[N-1], MOD - 2);
	for (int i = N - 1; i > 0; i--) inv[i-1] = inv[i] * i % MOD;
}
ll C(int n, int k) {
	if (k < 0 || k > n || n < 0) return 0;
	return fact[n] * inv[k] % MOD * inv[n-k] % MOD;
}
ll P(int n, int k) { return k < 0 || k > n ? 0 : fact[n] * inv[n-k] % MOD; }
