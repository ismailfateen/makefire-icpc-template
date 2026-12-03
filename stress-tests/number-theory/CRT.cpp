#include "../utilities/template.h"

#include "../../content/number-theory/CRT.h"

ll rmod(ll a, ll b) { return (a % b + b) % b; }

std::mt19937_64 rng(2);

ll randExp() {
	int e = rand() % 63; // 64
	return uniform_int_distribution<ll>(0, (ll)((1ULL << e) - 1))(rng);
}

int main(int argc, char** argv) {
	assert(crt(2, 3, 3, 5) == 8);
	// exhaustive brute for small moduli, incl. non-coprime and negative a, b
	ll solv = 0, nosol = 0;
	rep(m, 1, 41) rep(n, 1, 41) {
		ll g = __gcd(m, n), l = m / g * n;
		rep(a, -m + 1, m) rep(b, -n + 1, n) {
			ll x = -1;
			rep(y, 0, l) if (rmod(y, m) == rmod(a, m) && rmod(y, n) == rmod(b, n)) { x = y; break; }
			bool ok = (a - b) % g == 0;
			assert(ok == (x != -1)); // assert condition matches existence
			if (!ok) { nosol++; continue; }
			assert(crt(a, m, b, n) == x); // unique in [0, lcm)
			solv++;
		}
	}
	cout << solv << " solvable, " << nosol << " unsolvable small cases ok" << endl;
	rep(it,0,10000000) {
		ll a = randExp() * (rand() % 2 ? 1 : -1);
		ll b = randExp() * (rand() % 2 ? 1 : -1);
		ll m = randExp() + 1;
		ll n = randExp() + 1;
		ll g = __gcd(m, n);
		if (n * (__int128_t)m > LLONG_MAX) continue;
		if (n * (__int128_t)m > (1LL << 62) && (abs(a) > m || abs(b) > n)) continue;
		if ((a - b) % g == 0) {
			ll r = crt(a, m, b, n);
			if (rmod(r, m) != rmod(a, m) || rmod(r, n) != rmod(b, n)) {
				cout << a << endl;
				cout << b << endl;
				cout << m << endl;
				cout << n << endl;
			}
			assert(rmod(r, m) == rmod(a, m));
			assert(rmod(r, n) == rmod(b, n));
			if (-m < a && a < m && -n < b && b < n) {
				assert(0 <= r);
				assert(r < m*n/g);
			}
		}
	}
	// big non-coprime moduli near the 2^62 limit: m = g*u, n = g*v
	rep(it, 0, 2000000) {
		ll g = uniform_int_distribution<ll>(1, 1 << 20)(rng);
		ll u = uniform_int_distribution<ll>(1, (1LL << 40) / g + 1)(rng);
		ll v = uniform_int_distribution<ll>(1, (1LL << 62) / ((__int128)g * g * u) + 1)(rng);
		ll m = g * u, n = g * v;
		if ((__int128)m * n >= ((__int128)1 << 62)) continue;
		ll l = m / __gcd(m, n) * n;
		ll x = uniform_int_distribution<ll>(0, l - 1)(rng);
		ll a = x % m, b = x % n;
		if (rng() & 1) a -= m * (a > 0);
		if (rng() & 1) b -= n * (b > 0);
		assert(crt(a, m, b, n) == x);
	}
	auto t0 = chrono::steady_clock::now();
	ll s = 0;
	rep(it, 0, 10000000) s += crt(it % 1000003, 1000003, it % 998244353, 998244353);
	cout << "1e7 calls: " << chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count() << " ms (" << s << ")" << endl;
	cout<<"Tests passed!"<<endl;
}
