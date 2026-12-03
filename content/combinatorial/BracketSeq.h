/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (ballot numbers, reflection principle)
 * Description: Balanced bracket sequences of even length n, ordered
 *  lexicographically with '(' < ')', ranks 0-indexed.
 *  bways(r, b): \# ways to finish from balance b with r more chars
 *  (never below 0) $= \binom{r}{j}\frac{b+1}{r-j+1}$, $j = \frac{r-b}2$;
 *  exact, but capped at BLIM. \# sequences = bways(n, 0) (Catalan);
 *  \# with a given valid prefix P of balance b = bways(n - |P|, b).
 *  bracketUnrank(n, k): k-th sequence; needs k < bways(n, 0)
 *  (so any n works if k < BLIM). bracketRank(s): exact, needs
 *  n $\le 70$. bracketRank(s, md): rank mod md (md prime $> n$).
 *  nextBracket(s): next sequence in place, false if s is the last.
 * Usage: string s = bracketUnrank(6, 1); // "(()())"
 *  bracketRank(s) == 1; nextBracket(s); // s = "(())()"
 * Time: bways O(min(j, 80)), unrank $O(80 n)$, rank O(n) mod md
 *  (exact: n bways calls), nextBracket O(n)
 * Status: all sequences n <= 20 vs brute (rank exact/mod p, unrank,
 *  next, prefix counts); bways vs capped DP r <= 300; n <= 70 random
 *  rank(unrank(k)) = k; n = 2e5: rank(unrank(k), p) = k mod p and
 *  next(unrank(k)) = unrank(k+1); unrank/rank 2e5 < 0.01s each
 */
#pragma once

const ll BLIM = (ll)4e18;
ll bways(int r, int b) {
	if (b < 0 || b > r || (r - b) % 2) return 0;
	int j = (r - b) / 2; __int128 c = 1;
	rep(i,0,j) {
		c = c * (r - i) / (i + 1);
		if (c > (__int128)BLIM * (r + 1)) return BLIM;
	}
	return (ll)min<__int128>(BLIM, c * (b + 1) / (r - j + 1));
}
string bracketUnrank(int n, ll k) {
	string s; int b = 0;
	rep(i,0,n) {
		ll c = bways(n - i - 1, b + 1);
		if (k < c) s += '(', b++;
		else k -= c, s += ')', b--;
	}
	return s;
}
ll bracketRank(const string& s, ll md = 0) {
	int n = sz(s), b = 0;
	vector<ll> f(n + 1, 1), g(f), iv(f);
	if (md) rep(i,1,n+1) {
		if (i > 1) iv[i] = (md - md / i) * iv[md % i] % md;
		f[i] = f[i-1] * i % md, g[i] = g[i-1] * iv[i] % md;
	}
	auto C = [&](int a, int k) {
		return k < 0 ? 0 : f[a] * g[k] % md * g[a-k] % md;
	};
	ll r = 0;
	rep(i,0,n) {
		if (s[i] == '(') { b++; continue; }
		int L = n - i - 1, j = (L - b - 1) / 2;
		if (!md) r += bways(L, b + 1);
		else if (j >= 0) r = (r + C(L, j) - C(L, j - 1) + md) % md;
		b--;
	}
	return r;
}
bool nextBracket(string& s) {
	int n = sz(s), d = 0; // d = balance before i
	for (int i = n; i--;) {
		d += s[i] == '(' ? -1 : 1;
		if (s[i] == '(' && d > 0) {
			int L = n - i - 1, o = (L - d + 1) / 2;
			s = s.substr(0, i) + ')' + string(o, '(') +
				string(L - o, ')');
			return 1;
		}
	}
	return 0;
}
