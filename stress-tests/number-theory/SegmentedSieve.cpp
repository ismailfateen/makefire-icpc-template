#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/number-theory/SegmentedSieve.h"
#include "../../content/number-theory/MillerRabin.h"

int main() {
	const int N = 200000; vector<char> comp(N + 1); comp[0] = comp[1] = 1;
	for (int i = 2; i * i <= N; i++) if (!comp[i]) for (int j = i * i; j <= N; j += i) comp[j] = 1;
	rep(it, 0, 3000) {
		ll L = rnd(-5, N), R = rnd(L - 3, min<ll>(N, L + rnd(0, 2000)));
		if (it < 100) L = rnd(-3, 30), R = rnd(-3, 30);
		vector<ll> e; for (ll x = max(L, 0LL); x <= R; x++) if (!comp[x]) e.push_back(x);
		assert(primesIn(L, R) == e);
	}
	auto t0 = clock();
	for (ll L : {(ll)1e12 - 1000000, (ll)1e14 - 1000000}) {
		auto v = primesIn(L, L + 1000000);
		ll k = 0;
		for (ll x = L; x <= L + 1000000; x++) if (isPrime(x)) assert(v[k++] == x);
		assert(k == sz(v));
		printf("%d primes near %lld\n", sz(v), L);
	}
	printf("large %.3fs\n", (double)(clock() - t0) / CLOCKS_PER_SEC);
	cout << "OK" << endl;
}
