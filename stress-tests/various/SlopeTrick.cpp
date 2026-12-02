#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/SlopeTrick.h"

const int W = 400;
int main() {
	rep(it,0,20000) {
		Slope s; vector<ll> f(2 * W + 1, 0);
		int ops = (int)rnd(1, 30);
		rep(o,0,ops) {
			int t = (int)rnd(0, 5); ll a = rnd(-30, 30);
			vector<ll> g = f;
			rep(i,0,2*W+1) {
				ll x = i - W;
				if (t == 0) g[i] += max(0LL, x - a);
				if (t == 1) g[i] += max(0LL, a - x);
				if (t == 2) g[i] += abs(x - a);
				if (t == 3 && i) g[i] = min(g[i], g[i - 1]);
			}
			if (t == 4) for (int i = 2 * W - 1; i >= 0; i--) g[i] = min(g[i], g[i + 1]);
			if (t == 5) {
				ll lo = rnd(-3, 3), hi = rnd(lo, 3);
				rep(i,0,2*W+1) {
					g[i] = LLONG_MAX;
					for (ll y = i - hi; y <= i - lo; y++)
						g[i] = min(g[i], f[min(max(y, 0LL), 2LL * W)]);
				}
				s.shift(lo, hi);
			}
			if (t == 0) s.addR(a);
			if (t == 1) s.addL(a);
			if (t == 2) s.addAbs(a);
			if (t == 3) s.prefMin();
			if (t == 4) s.sufMin();
			f = g;
			ll m = *min_element(all(f));
			assert(m == s.mn);
			int p = 0, q = 2 * W;
			while (f[p] != m) p++;
			while (f[q] != m) q--;
			assert(s.lo() == -Slope::IN ? p < 10 : s.lo() == p - W);
			assert(s.hi() == Slope::IN ? q > 2 * W - 10 : s.hi() == q - W);
		}
	}
	// classic: min cost to make array non-decreasing, vs O(n * V) dp
	rep(it,0,300) {
		int n = (int)rnd(1, 30); vector<ll> v(n);
		for (auto& x : v) x = rnd(0, 20);
		Slope s;
		for (ll a : v) s.prefMin(), s.addAbs(a);
		vector<ll> dp(21, 0);
		for (ll a : v) {
			rep(x,1,21) dp[x] = min(dp[x], dp[x - 1]);
			rep(x,0,21) dp[x] += abs(x - a);
		}
		assert(*min_element(all(dp)) == s.mn);
	}
	Slope s;
	rep(i,0,1000000) s.prefMin(), s.addAbs(rnd(0, 1e9));
	cout << s.mn % 2 << " OK" << endl;
}
