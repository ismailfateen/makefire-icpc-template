/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Du's sieve (folklore)
 * Description: Prefix sums $\Phi(n) = \sum_{i \le n} \varphi(i)$ and
 *  Mertens $M(n) = \sum_{i \le n} \mu(i)$ for $n \le 10^{11}$, via
 *  $\sum_{d=1}^n \Phi(\lfloor n/d \rfloor) = n(n+1)/2$ and
 *  $\sum_{d=1}^n M(\lfloor n/d \rfloor) = 1$. Call init() once;
 *  values below S come from a linear sieve, the rest are memoized
 *  (memo stays valid across queries). Pick $S \approx n^{2/3}$.
 *  $\Phi(10^{10}) \approx 3 \cdot 10^{19}$ overflows ll: phiSum
 *  returns \_\_int128 (for mod p: reduce r and use n(n+1)/2 mod p).
 *  sphi[i], smu[i] ($i < S$) are the prefix sums, so
 *  $\varphi(i)$ = sphi[i]-sphi[i-1]. Memory: 12S bytes.
 *  Same scheme works for any f with easy prefix sums of g and
 *  f*g (Dirichlet convolution).
 * Usage: init(); ll m = mertens(1e10); __int128 p = phiSum(1e10);
 * Time: $O(S + n/\sqrt{S})$. S = 5e6: init 0.07 s, then
 *  n = 1e10 takes 0.09 s each, n = 1e11 0.9 s each.
 * Status: vs Eratosthenes brute for n $\le$ 5e7 (also with
 *  S = 100, 1000, 77777); M(1e9) = -222, $\Phi$(1e9) =
 *  303963551173008414 by segmented brute; $\Phi$ via $\mu$ to 1e11
 */
#pragma once

const int S = 5e6; // ~ n^(2/3)
ll sphi[S]; int smu[S];
void init() {
	vi pr; vector<bool> c(S); sphi[1] = smu[1] = 1;
	rep(i,2,S) {
		if (!c[i]) pr.push_back(i), sphi[i] = i - 1, smu[i] = -1;
		for (int p : pr) {
			if ((ll)i * p >= S) break;
			c[i*p] = 1;
			if (i % p == 0) { sphi[i*p] = sphi[i] * p, smu[i*p] = 0; break; }
			sphi[i*p] = sphi[i] * (p - 1), smu[i*p] = -smu[i];
		}
	}
	rep(i,1,S) sphi[i] += sphi[i-1], smu[i] += smu[i-1];
}
unordered_map<ll, ll> mM;
unordered_map<ll, __int128> mP;
ll mertens(ll n) {
	if (n < S) return smu[n];
	if (mM.count(n)) return mM[n];
	ll r = 1;
	for (ll l = 2, q; l <= n; l = q + 1)
		q = n / (n / l), r -= (q - l + 1) * mertens(n / l);
	return mM[n] = r;
}
__int128 phiSum(ll n) {
	if (n < S) return sphi[n];
	if (mP.count(n)) return mP[n];
	__int128 r = (__int128)n * (n + 1) / 2;
	for (ll l = 2, q; l <= n; l = q + 1)
		q = n / (n / l), r -= (q - l + 1) * phiSum(n / l);
	return mP[n] = r;
}
