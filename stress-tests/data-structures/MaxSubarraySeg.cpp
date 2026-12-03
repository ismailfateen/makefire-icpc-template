#include "../utilities/template.h"

#include "../../content/data-structures/MaxSubarraySeg.h"

mt19937 rng(3);

ll kadane(vector<ll>& a, int l, int r) { // non-empty, [l, r]
	ll best = LLONG_MIN, cur = 0;
	rep(i,l,r+1) {
		cur = max(cur + a[i], a[i]);
		best = max(best, cur);
	}
	return best;
}
ll brute(vector<ll>& a, int l, int r) { // O(n^2) independent
	ll best = LLONG_MIN;
	rep(i,l,r+1) { ll s = 0; rep(j,i,r+1) s += a[j], best = max(best, s); }
	return best;
}

int main() {
	rep(it,0,20000) {
		int n = rng() % 40 + 1;
		ll V = it % 3 == 0 ? 1 : 1000000000;
		bool neg = it % 4 == 0;
		auto gen = [&]() -> ll {
			ll x = (ll)(rng() % (2 * V + 1)) - V;
			return neg ? -abs(x) - (it % 8 == 0) : x;
		};
		vector<ll> a(n);
		for (ll& x : a) x = gen();
		MaxSub t(a);
		rep(op,0,100) {
			if (rng() % 2) {
				int i = rng() % n; a[i] = gen(); t.update(i, a[i]);
			} else {
				int l = rng() % n, r = rng() % n;
				if (l > r) swap(l, r);
				auto nd = t.query(l, r);
				ll k = kadane(a, l, r);
				assert(nd.b == k && k == brute(a, l, r));
				ll s = 0, p = LLONG_MIN, q = LLONG_MIN;
				rep(i,l,r+1) s += a[i], p = max(p, s);
				ll s2 = 0;
				for (int i = r; i >= l; i--) s2 += a[i], q = max(q, s2);
				assert(nd.s == s && nd.p == p && nd.q == q);
			}
		}
	}
	puts("random ok");
	int n = 200000;
	vector<ll> a(n);
	for (ll& x : a) x = (ll)(rng() % 2000000001) - 1000000000;
	auto t0 = clock();
	MaxSub t(a); ll h = 0;
	rep(i,0,n) {
		int l = rng() % n, r = rng() % n;
		if (l > r) swap(l, r);
		if (i % 2) t.update(l, (ll)(rng() % 2000000001) - 1000000000);
		else h ^= t.query(l, r).b;
	}
	printf("n=q=2e5: %.3fs (%lld)\n", double(clock() - t0) / CLOCKS_PER_SEC, h);
	puts("Tests passed");
}
