#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/number-theory/PohligHellman.h"
#include "../../content/number-theory/ModKthRoot.h"

int main() {
	int cases = 0;
	rep(p,2,600) if (isPrime(p)) {
		rep(g,1,p) {
			vector<ll> first(p, -1);
			ll e = 1;
			rep(x,0,p) { if (first[e] < 0) first[e] = x; e = e * g % p; }
			rep(h,0,p) {
				assert(discreteLog(g, h, p) == first[h]);
				assert(discreteLog(g + p, h + 2 * p, p) == first[h]);
				cases++;
			}
		}
		// kth root
		rep(k,0,p + 3) {
			vector<int> has(p);
			rep(x,0,p) {
				ll v = 1; rep(i,0,k) v = v * x % p;
				has[v] = 1;
			}
			rep(a,0,p) {
				ll r = kthRoot(a, k, p);
				if (!has[a]) { assert(r == -1); continue; }
				assert(0 <= r && r < p);
				ll v = 1; rep(i,0,k) v = v * r % p;
				assert(v == a);
				cases++;
			}
		}
	}
	// large primes
	auto t = clock();
	vector<ull> ps = {998244353, 1000000007, 4611686018427387847ULL,
		(1ULL << 61) - 1, 3ULL * (1ULL << 30) * 5 * 7 * 11 * 13 + 1};
	rep(it,0,300) {
		ull p;
		if (it < 200) p = ps[it % 3];
		else do p = rnd(1e11, 1e12); while (!isPrime(p));
		if (it >= 100 && it < 130) p = ps[3];
		if (!isPrime(ps[4])) ps[4] = 998244353;
		if (it >= 130 && it < 160) p = ps[4];
		if (p == ps[2]) continue; // not smooth, skip
		ull g = rnd(2, p - 1), x = rnd(0, p - 2), h = modpow(g, x, p);
		ll r = discreteLog(g, h, p);
		assert(r >= 0 && modpow(g, r, p) == h && (ull)r <= x);
		ull k = rnd(1, 1e18), a = modpow(rnd(1, p - 1), k, p);
		ll y = kthRoot(a, k, p);
		assert(y >= 0 && modpow(y, k, p) == a);
		cases++;
	}
	printf("large: %.3fs\n", (double)(clock() - t) / CLOCKS_PER_SEC);
	printf("cases %d OK\n", cases);
}
