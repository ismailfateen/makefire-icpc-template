#include "../utilities/template.h"

#include "../../content/number-theory/Fibonacci.h"

// No argument: iterative check. With argument: reads "n m" lines and
// prints F(n) F(n+1) mod m (driven by Fibonacci.py).
int main(int argc, char**) {
	if (argc > 1) {
		ll n, m;
		while (scanf("%lld %lld", &n, &m) == 2) {
			auto [a, b] = fib(n, m);
			printf("%lld %lld\n", a, b);
		}
		return 0;
	}
	mt19937_64 rng(8);
	vector<ll> ms = {1, 2, 3, 5, 10, 1000000007, 998244353,
		(1LL << 31) - 1, 1LL << 31, 1000000000000000000LL,
		999999999999999989LL, (ll)(rng() % 1000000000000000000LL) + 1};
	for (ll m : ms) {
		ll a = 0, b = 1 % m;
		rep(n,0,100001) {
			auto r = fib(n, m);
			assert(r.first == a && r.second == b);
			ll c = a + b >= m ? a + b - m : a + b;
			a = b, b = c;
		}
	}
	puts("iterative ok");
	auto t = clock();
	ll h = 0;
	rep(i,0,1000000) h ^= fib(rng() % (1LL << 62), 999999999999999989LL).first;
	printf("1e6 calls n~4e18, m~1e18: %.3fs (%lld)\n",
		double(clock() - t) / CLOCKS_PER_SEC, h);
}
