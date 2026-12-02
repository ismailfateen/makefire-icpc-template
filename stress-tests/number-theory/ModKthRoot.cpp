#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/number-theory/ModKthRoot.h"

int main() {
	int cnt = 0;
	for (ll p = 2; p < 300; p++) {
		if (!isPrime(p)) continue;
		rep(k, 0, 2 * p + 3) rep(a, 0, p) {
			bool ex = 0;
			rep(x, 0, p) if (modpow(x, k, p) == (ull)a) ex = 1;
			ll r = kthRoot(a, k, p);
			if (!ex) assert(r == -1);
			else assert(r >= 0 && r < p && modpow(r, k, p) == (ull)a);
			cnt++;
		}
	}
	for (ull p : {998244353ULL, 1000000007ULL, 1000000000039ULL}) rep(it, 0, 300) {
		ull x = rnd(0, p - 1), k = rnd(0, 1e18), a = modpow(x, k, p);
		ll r = kthRoot(a, k, p);
		assert(r >= 0 && modpow(r, k, p) == a); cnt++;
		k = rnd(1, 100), a = rnd(0, p - 1);
		ull d = __gcd(k, p - 1); r = kthRoot(a, k, p);
		bool ex = a == 0 || modpow(a, (p - 1) / d, p) == 1;
		assert(ex == (r >= 0)); if (ex) assert(modpow(r, k, p) == a);
	}
	printf("%d cases\n", cnt);
	cout << "OK" << endl;
}
