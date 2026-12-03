#include "../utilities/template.h"

#include "../../content/number-theory/PowerTower.h"

// Driven by PowerTower.py: reads "k m a0 .. a_{k-1}" per line,
// prints tower(a, m). With argument "time": timing run.
int main(int argc, char**) {
	if (argc > 1) {
		mt19937 rng(2);
		int k = 100000;
		vector<ll> a(k);
		ll h = 0;
		auto t = clock();
		rep(it,0,20) {
			for (ll& x : a) x = rng() % 1000000000 + 2;
			h ^= tower(a, 999999937 - 2 * it); // big phi chains
		}
		vector<ll> ones(k, 1); ones[0] = 2; // c[] loop on a cheap tower
		h ^= tower(ones, 1000000000);
		printf("20 towers len 1e5, m~1e9: %.3fs (%lld)\n",
			double(clock() - t) / CLOCKS_PER_SEC, h);
		return 0;
	}
	int k; ll m;
	while (scanf("%d %lld", &k, &m) == 2) {
		vector<ll> a(k);
		for (ll& x : a) assert(scanf("%lld", &x) == 1);
		printf("%lld\n", tower(a, m));
	}
}
