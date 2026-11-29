/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore, Granville
 * Description: Lucas: $\binom{n}{k} \bmod p$ for a small prime $p$ ($p \le 10^7$) and huge $n, k$.
 *  BinomPE gives $\binom{n}{k} \bmod p^e$ for $p^e \le 10^7$, any $n, k \le 10^{18}$:
 *  write $n! = p^{c} \cdot u$, $u$ coprime to $p$, computed as
 *  $u(n) = g(p^e)^{\lfloor n/p^e \rfloor} g(n \bmod p^e) \, u(\lfloor n/p \rfloor)$ with
 *  $g(i) = \prod_{j \le i, p \nmid j} j$ (and $g(p^e) = \pm 1$).
 *  For composite $M$: factor $M = \prod p_i^{e_i}$, compute each, then combine with crt() (CRT.h).
 * Usage: Lucas L(13); L.C(n, k);
 *  BinomPE B(2, 1<<10); B.C(n, k); // mod 1024
 *  ll r = 0, m = 1; for each (p,pe): r = crt(r, m, BinomPE(p,pe).C(n,k), pe), m *= pe;
 * Time: O(p) or O(p^e) precomputation, $O(\log_p n)$ per query
 * Status: stress-tested against Pascal's triangle
 */
#pragma once

#include "euclid.h"

struct Lucas {
	ll p; vector<ll> f, fi;
	Lucas(ll p) : p(p), f(p, 1), fi(p, 1) {
		rep(i,1,p) f[i] = f[i-1] * i % p;
		fi[p-1] = p - 1; // Wilson: (p-1)! = -1, self-inverse
		for (ll i = p - 1; i > 0; i--) fi[i-1] = fi[i] * i % p;
	}
	ll C(ll n, ll k) {
		if (k < 0 || k > n) return 0;
		ll r = 1;
		for (; k && r; n /= p, k /= p) {
			ll a = n % p, b = k % p;
			r = a < b ? 0 : r * f[a] % p * fi[b] % p * fi[a-b] % p;
		}
		return r;
	}
};

struct BinomPE {
	ll p, pe; vector<ll> g;
	BinomPE(ll p, ll pe) : p(p), pe(pe), g(pe, 1) {
		rep(i,1,pe) g[i] = g[i-1] * (i % p ? i : 1) % pe;
	}
	ll u(ll n, ll& c) { // n! = p^c * u(n), c is added to
		ll r = 1;
		for (; n; n /= p) {
			if (n / pe % 2) r = r * g[pe-1] % pe;
			r = r * g[n % pe] % pe; c += n / p;
		}
		return r;
	}
	ll C(ll n, ll k) {
		if (k < 0 || k > n) return 0;
		ll c = 0, d = 0, x, y;
		ll a = u(n, c), b = u(k, d) * u(n-k, d) % pe;
		euclid(b, pe, x, y);
		ll r = a * ((x % pe + pe) % pe) % pe;
		for (c -= d; c-- && r;) r = r * p % pe;
		return r;
	}
};
