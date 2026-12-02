#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/number-theory/ModPow.h"
#include "../../content/number-theory/PrimeCounting.h"
#include "../../content/number-theory/PrimitiveRoot.h"

int main() {
	const int L = 2000000; vector<char> comp(L + 1); vi pi(L + 1);
	comp[0] = comp[1] = 1;
	for (int i = 2; i * i <= L; i++) if (!comp[i]) for (int j = i * i; j <= L; j += i) comp[j] = 1;
	rep(i, 1, L + 1) pi[i] = pi[i - 1] + !comp[i];
	rep(n, 0, 3000) assert(primePi(n) == pi[n]);
	rep(it, 0, 2000) { ll n = rnd(0, L); assert(primePi(n) == pi[n]); }
	for (ll k = 1; k * k <= L; k++) for (ll n : {k * k - 1, k * k, k * k + 1}) if (n >= 0 && n <= L) assert(primePi(n) == pi[n]);
	assert(primePi(1e9) == 50847534);
	assert(primePi(1e10) == 455052511);
	auto t = clock();
	assert(primePi(1e11) == 4118054813LL);
	printf("pi(1e11): %.3fs\n", (double)(clock() - t) / CLOCKS_PER_SEC);
	// primitive roots
	int cnt = 0;
	rep(p, 2, 30000) if (!comp[p]) {
		ll g = primitiveRoot(p), b = -1;
		for (ll c = 1; c < p && b < 0; c++) {
			ll x = 1; int ord = 0;
			do { x = x * c % p; ord++; } while (x != 1);
			if (ord == p - 1) b = c;
		}
		assert(g == b); cnt++;
	}
	assert(primitiveRoot(998244353) == 3);
	assert(primitiveRoot(1000000007) == 5);
	assert(primitiveRoot(2) == 1);
	// big primes: check g has full order via factor
	for (ull p : {1000000000000000003ULL, 999999999999999989ULL, 4611686018427387847ULL}) {
		if (!isPrime(p)) continue;
		ull g = primitiveRoot(p);
		for (ull q : factor(p - 1)) assert(modpow(g, (p - 1) / q, p) != 1);
		assert(modpow(g, p - 1, p) == 1);
		printf("p=%llu g=%llu\n", p, g);
	}
	printf("NT OK (%d primes checked)\n", cnt);
}
