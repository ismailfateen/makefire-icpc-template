/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Linear sieve for $1 \le i <$ LIM: spf[i] = smallest prime factor,
 *  phi[i], mu[i] (Euler phi, Mobius mu), pr = all primes $<$ LIM.
 *  Factorize any $1 \le x <$ LIM in $O(\log x)$ by repeatedly dividing by spf[x].
 *  Mobius inversion: \#pairs with gcd = 1 among $a_i$: $\sum_d \mu(d) \binom{cnt_d}{2}$,
 *  where $cnt_d$ = \#$a_i$ divisible by d.
 * Usage: sieve(); factor(x) // vector of (prime, exponent)
 * Time: O(LIM)
 * Status: stress-tested against brute force
 */
#pragma once

const int LIM = 1e7 + 1;
int spf[LIM], phi[LIM]; signed char mu[LIM]; vi pr;
void sieve() {
	phi[1] = mu[1] = 1;
	rep(i,2,LIM) {
		if (!spf[i]) spf[i] = i, pr.push_back(i), phi[i] = i - 1, mu[i] = -1;
		for (int p : pr) {
			if (p > spf[i] || (ll)i * p >= LIM) break;
			spf[i * p] = p;
			if (p == spf[i]) { phi[i * p] = phi[i] * p; mu[i * p] = 0; }
			else { phi[i * p] = phi[i] * (p - 1); mu[i * p] = -mu[i]; }
		}
	}
}
vector<pii> factor(int x) {
	vector<pii> f;
	while (x > 1) {
		int p = spf[x], e = 0;
		while (x % p == 0) x /= p, e++;
		f.push_back({p, e});
	}
	return f;
}
