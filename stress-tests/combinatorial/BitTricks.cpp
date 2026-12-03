#include "../utilities/template.h"

#include "../../content/combinatorial/BitTricks.h"

mt19937_64 rng(3);

int main() {
	// bit identities and builtins on random + edge values
	vector<ll> xs = {1, 2, 3, 5, 6, 7, 8, (1LL << 62), (1LL << 62) + 1,
		LLONG_MAX, LLONG_MAX - 1};
	rep(i,0,100000) xs.push_back((ll)(rng() >> (rng() % 63 + 1)) | 1);
	rep(i,0,100000) xs.push_back((ll)(rng() >> 1) + 1 - (rng() & 1));
	for (ll x : xs) if (x > 0) {
		int lo = 0; while (!(x >> lo & 1)) lo++;
		int hi = 62; while (!(x >> hi & 1)) hi--;
		int z = 0; while (x >> z & 1) z++;
		int pc = 0; rep(b,0,63) pc += x >> b & 1;
		assert((x & -x) == 1LL << lo && (x & (x - 1)) == x - (1LL << lo));
		if (z < 63) {
			assert((x | (x + 1)) == (x | 1LL << z));
			assert((~x & (x + 1)) == 1LL << z);
		}
		assert(__builtin_ctzll(x) == lo && __builtin_ffsll(x) == lo + 1);
		assert(__lg(x) == hi && 63 - __builtin_clzll(x) == hi);
		assert(__builtin_popcountll(x) == pc);
		assert(__builtin_parityll(x) == pc % 2);
		int y = (int)(x & INT_MAX);
		if (y) assert(__lg(y) == 31 - __builtin_clz(y));
	}
	assert(__builtin_ffsll(0) == 0);
	// Gosper: all k-subsets of n in increasing order
	rep(n,1,17) rep(k,1,n+1) {
		vector<ll> v;
		for (ll x = (1LL << k) - 1; x < 1LL << n; x = nextComb(x))
			v.push_back(x);
		vector<ll> w;
		rep(m,0,1<<n) if (__builtin_popcount(m) == k) w.push_back(m);
		assert(v == w);
	}
	// n = 62 edge: last subset of k bits, next is >= 2^62
	rep(k,1,63) {
		ll x = ((1LL << k) - 1) << (62 - k);
		assert(nextComb(x) >= 1LL << 62 || k == 62);
	}
	rep(it,0,200000) {
		ll x = (ll)(rng() >> 2) | 1;
		ll y = nextComb(x), b = x + 1;
		int pc = __builtin_popcountll(x);
		while (__builtin_popcountll(b) != pc) b++;
		assert(y == b);
	}
	puts("gosper ok");
	// submask / supermask enumeration
	rep(n,0,13) {
		ll tot = 0;
		rep(m,0,1<<n) {
			vi v, w;
			subs(m, [&](int s) { v.push_back(s); });
			for (int s = (1 << n) - 1; s >= 0; s--)
				if ((s & m) == s) w.push_back(s);
			assert(v == w);
			tot += sz(v);
			vi a, c;
			sups(m, n, [&](int s) { a.push_back(s); });
			rep(s,0,1<<n) if ((s & m) == m) c.push_back(s);
			assert(a == c);
		}
		ll p3 = 1; rep(i,0,n) p3 *= 3;
		assert(tot == p3);
	}
	puts("subs/sups ok");
	// gray code
	rep(i,0,1<<20) {
		ll g = gray(i), h = gray(i + 1);
		assert(__builtin_popcountll(g ^ h) == 1);
		assert((g ^ h) == 1LL << __builtin_ctz(i + 1));
		assert(grayInv(g) == i);
	}
	rep(it,0,200000) {
		ll x = (ll)(rng() >> 1);
		assert(grayInv(gray(x)) == x && gray(grayInv(x)) == x);
		ll g = gray(x), h = gray(x + 1);
		if (x < LLONG_MAX) assert(__builtin_popcountll(g ^ h) == 1);
	}
	rep(n,0,16) {
		vector<bool> seen(1 << n);
		int prev = -1, cnt = 0;
		grayWalk(n, [&](int m, int b) {
			assert(!seen[m]); seen[m] = 1; cnt++;
			if (prev < 0) assert(m == 0 && b == -1);
			else assert((prev ^ m) == 1 << b);
			assert(m == gray(cnt - 1));
			prev = m;
		});
		assert(cnt == 1 << n);
	}
	puts("gray ok");
	// bases
	auto check = [&](ll x, int b) {
		vi d = toBase(x, b);
		assert(fromBase(d, b) == x);
		for (int c : d) assert(0 <= c && c < abs(b));
		if (sz(d)) assert(d.back() != 0);
		else assert(x == 0);
	};
	for (int b = 2; b <= 36; b++) {
		rep(x,0,3000) check(x, b), check(x - 1500, -b);
		rep(it,0,3000) {
			check((ll)(rng() >> 1), b);
			check((ll)(rng() >> 4) - (1LL << 59), -b);
		}
	}
	assert(toBase(LLONG_MAX, 2) == vi(63, 1));
	// negabinary vs the (x + M) ^ M trick (as 64-bit unsigned)
	const uint64_t M = 0xAAAAAAAAAAAAAAAAULL;
	rep(it,0,300000) {
		ll x = (ll)(rng() >> 4) - (1LL << 59);
		if (it < 2001) x = it - 1000;
		uint64_t u = ((uint64_t)x + M) ^ M, v = 0;
		vi d = toBase(x, -2);
		rep(i,0,sz(d)) v |= (uint64_t)d[i] << i;
		assert(u == v);
	}
	// balanced ternary: all digit strings of length <= 9 (top != 0)
	// map bijectively to [-(3^9-1)/2, (3^9-1)/2]
	{
		int L = 9, p = 1; rep(i,0,L) p *= 3;
		map<ll, vi> rep_;
		rep(m,0,p) {
			vi d; int t = m;
			rep(i,0,L) d.push_back(t % 3 - 1), t /= 3;
			while (sz(d) && !d.back()) d.pop_back();
			ll v = fromBase(d, 3);
			assert(!rep_.count(v)); rep_[v] = d;
		}
		assert(sz(rep_) == p);
		for (auto& [v, d] : rep_) assert(balTern(v) == d);
	}
	rep(it,0,300000) {
		ll x = (ll)(rng() >> 3) - (1LL << 60);
		vi d = balTern(x);
		assert(fromBase(d, 3) == x);
		for (int c : d) assert(-1 <= c && c <= 1);
		if (sz(d)) assert(d.back());
	}
	puts("bases ok");
	// timing: 3^n submask loop and all 26-subsets of 32? (keep small)
	auto t0 = clock();
	ll s = 0;
	rep(m,0,1<<16) subs(m, [&](int x) { s += x; });
	ll c = 0;
	for (ll x = (1LL << 15) - 1; x < 1LL << 30; x = nextComb(x)) c++;
	assert(c == 155117520);
	printf("3^16 submasks + C(30,15) Gosper: %.3fs (%lld)\n",
		double(clock() - t0) / CLOCKS_PER_SEC, s & 1);
	puts("Tests passed!");
}
