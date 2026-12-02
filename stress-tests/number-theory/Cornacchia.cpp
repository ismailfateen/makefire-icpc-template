#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/number-theory/Cornacchia.h"

int main() {
	int cnt = 0;
	rep(m, 2, 400) rep(d, 1, 60) {
		if (__gcd(m, d) != 1) continue;
		bool prim = 0;
		for (ll x = 0; x * x <= m; x++) for (ll y = 0; x*x + d*y*y <= m; y++)
			if (x*x + d*y*y == m && __gcd(x, y) == 1) prim = 1;
		bool any = 0;
		rep(r, 0, m) if (((ll)r * r + d) % m == 0) {
			ll x = -1, y = -1;
			if (cornacchia(d, m, r, x, y)) {
				any = 1, cnt++;
				assert(x >= 0 && y >= 0 && x*x + d*y*y == m && __gcd(x, y) == 1);
				assert((x - (ll)r * y) % m == 0 || (x + (ll)r * y) % m == 0);
			}
		}
		assert(any == prim);
	}
	// large primes, d = 1: root of -1
	rep(it, 0, 200) {
		ll p = rnd(2, 3e9);
		bool pr = p > 1; for (ll i = 2; i * i <= p; i++) if (p % i == 0) { pr = 0; break; }
		if (!pr || p % 4 != 1) continue;
		auto mp = [&](ll b, ll e) { ll r = 1; b %= p; for (; e; e >>= 1, b = (__int128)b*b%p) if (e&1) r = (__int128)r*b%p; return r; };
		ll c = 2; while (mp(c, (p-1)/2) != p-1) c++;
		ll r = mp(c, (p-1)/4), x, y;
		assert(cornacchia(1, p, r, x, y) && x*x + y*y == p);
		cnt++;
	}
	printf("%d solutions\n", cnt);
	cout << "OK" << endl;
}
