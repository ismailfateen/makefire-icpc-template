/**
 * Author: Noam527
 * Date: 2019-04-24
 * License: CC0
 * Source: folklore
 * Description: modpow(b, e) = $b^e \bmod$ mod for $e \ge 0$, by binary
 *  exponentiation. mod is a global const (default $10^9+7$). Needs
 *  $0 \le b <$ mod. Inverse for prime mod: modpow(a, mod - 2).
 * Usage: ll x = modpow(2, n);
 * Time: O(\log e)
 * Status: tested
 */
#pragma once

const ll mod = 1000000007; // faster if const

ll modpow(ll b, ll e) {
	ll ans = 1;
	for (; e; b = b * b % mod, e /= 2)
		if (e & 1) ans = ans * b % mod;
	return ans;
}
