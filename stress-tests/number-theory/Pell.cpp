#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/number-theory/Pell.h"

int main() {
	int cnt = 0;
	rep(D, 2, 1021) {
		ll r = sqrtl(D); while (r * r > D) r--; while ((r+1)*(r+1) <= D) r++;
		if (r * r == D) continue;
		for (int s : {1, -1}) {
			auto [x, y] = pell(D, s);
			ll bx = 0, by = 0;
			for (ll yy = 1; yy <= 3000000; yy++) {
				ll t = D * yy * yy + s;
				ll q = sqrtl(t); while (q * q > t) q--; while ((q+1)*(q+1) <= t) q++;
				if (q * q == t) { bx = q, by = yy; break; }
			}
			if (bx) { assert(x == bx && y == by); cnt++; }
			else if (x) {
				assert(y > 3000000);
				// verify identity mod two primes
				for (lll P : {(lll)1000000007, (lll)998244353}) {
					lll X = x % P, Y = y % P;
					assert(((X * X - D * (Y * Y % P)) % P - s) % P == 0);
				}
			}
			if (s == -1 && !x) {
				// period even: brute found none either
				assert(!bx);
			}
		}
	}
	auto [x, y] = pell(61); assert(x == 1766319049 && y == 226153980);
	printf("checked %d exact vs brute\n", cnt);
	cout << "OK" << endl;
}
