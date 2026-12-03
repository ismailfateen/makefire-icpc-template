#include "../utilities/template.h"

#include "../../content/data-structures/SlidingMedian.h"

mt19937 rng(5);

int main() {
	rep(it,0,30000) {
		int n = rng() % 40 + 1, k = rng() % n + 1;
		ll V = it % 4 == 0 ? 1 : it % 4 == 1 ? 3 : 1000000000;
		vector<ll> a(n);
		for (ll& x : a) x = (ll)(rng() % (2 * V + 1)) - V;
		SlidingMedian s;
		assert(s.cost() == 0);
		rep(i,0,n) {
			s.insert(a[i]);
			if (i >= k) s.erase(a[i - k]);
			int lo = max(0, i - k + 1);
			vector<ll> w(a.begin() + lo, a.begin() + i + 1);
			sort(all(w));
			ll med = w[(sz(w) - 1) / 2];
			assert(s.median() == med);
			// independent: min over all candidate targets
			ll best = LLONG_MAX;
			for (ll t : w) {
				ll c = 0;
				for (ll x : w) c += abs(x - t);
				best = min(best, c);
			}
			assert(s.cost() == best);
		}
		// random erase-all order, incl. going back to empty
		vector<ll> b(a); shuffle(all(b), rng);
		SlidingMedian t;
		for (ll x : a) t.insert(x);
		multiset<ll> ms(all(a));
		for (ll x : b) {
			t.erase(x), ms.erase(ms.find(x));
			if (ms.empty()) { assert(t.cost() == 0); continue; }
			vector<ll> w(all(ms));
			assert(t.median() == w[(sz(w) - 1) / 2]);
		}
	}
	puts("random ok");
	int n = 200000, k = 1000;
	vector<ll> a(n);
	for (ll& x : a) x = rng() % 1000000000;
	auto t0 = clock();
	SlidingMedian s; ll h = 0;
	rep(i,0,n) {
		s.insert(a[i]);
		if (i >= k) s.erase(a[i - k]);
		h ^= s.cost() + s.median();
	}
	printf("n=2e5: %.3fs (%lld)\n", double(clock() - t0) / CLOCKS_PER_SEC, h);
	puts("Tests passed");
}
