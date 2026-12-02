/**
 * Author: Unknown
 * Date: 2014-11-27
 * Source: somewhere on github
 * Description: Determinant of an integer matrix modulo mod, which need not be
 *  prime (Euclid-style row reduction, no inverses), $mod < 3 \cdot 10^9$.
 *  Entries must satisfy $|a_{ij}| < mod$. Destroys a. Returns a value in [0, mod).
 *  Remove the \% mod parts for a pure-integer version (if values fit in ll).
 *  Defines its own global mod (clashes with ModPow.h).
 * Usage: vector<vector<ll>> a = {{2, 1}, {1, 3}}; ll d = det(a); // 5
 * Time: $O(N^3)$
 * Status: bruteforce-tested for N <= 3, mod <= 7
 */
#pragma once

const ll mod = 12345;
ll det(vector<vector<ll>>& a) {
	int n = sz(a); ll ans = 1;
	rep(i,0,n) {
		rep(j,i+1,n) {
			while (a[j][i] != 0) { // gcd step
				ll t = a[i][i] / a[j][i];
				if (t) rep(k,i,n)
					a[i][k] = (a[i][k] - a[j][k] * t) % mod;
				swap(a[i], a[j]);
				ans *= -1;
			}
		}
		ans = ans * a[i][i] % mod;
		if (!ans) return 0;
	}
	return (ans + mod) % mod;
}
