/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Lucy_Hedgehog, https://projecteuler.net/thread=10;page=5#111677
 * Description: Counts primes $\le n$. After the loop, lo[i] = $\pi(i)$ and
 *  hi[i] = $\pi(\lfloor n/i \rfloor)$ for $i \le \sqrt n$. For the sum of primes
 *  use $i(i+1)/2-1$ as initial values and multiply the bracket by p.
 * Usage: ll c = primePi(1e11);
 * Time: O(n^{3/4}), 0.2s for $n = 10^{11}$
 * Status: stress-tested against sieve, known values
 */
#pragma once

ll primePi(ll n) {
	ll r = sqrtl(n);
	while (r * r > n) r--;
	while ((r + 1) * (r + 1) <= n) r++;
	vector<ll> lo(r + 2), hi(r + 2);
	rep(i,1,r+1) lo[i] = i - 1, hi[i] = n / i - 1;
	for (ll p = 2; p <= r; p++) if (lo[p] > lo[p - 1]) {
		ll c = lo[p - 1], q = p * p;
		for (ll i = 1; i <= r && n / i >= q; i++)
			hi[i] -= (i * p <= r ? hi[i * p] : lo[n / (i * p)]) - c;
		for (ll i = r; i >= q; i--) lo[i] -= lo[i / p] - c;
	}
	return hi[1];
}
