#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/SMAWK.h"

int main() {
	rep(it,0,30000) {
		int n = (int)rnd(0, 12), m = (int)rnd(1, 12);
		ll V = rnd(0, 3);
		vector<vector<ll>> a(n + 1, vector<ll>(m + 1, 0));
		rep(i,1,n+1) rep(j,1,m+1)
			a[i][j] = a[i-1][j] + a[i][j-1] - a[i-1][j-1] - rnd(0, V) * (rnd(0, 2) == 0);
		vector<ll> R(n + 1), C(m + 1);
		for (auto& x : R) x = rnd(-5, 5);
		for (auto& x : C) x = rnd(-5, 5) * (it % 2);
		auto f = [&](int i, int j) { return a[i + 1][j + 1] + R[i] + C[j]; };
		ll calls = 0;
		vi arg = smawk(n, m, [&](int i, int j) { calls++; return f(i, j); });
		assert(sz(arg) == n);
		rep(i,0,n) {
			int b = 0;
			rep(j,0,m) if (f(i, j) < f(i, b)) b = j;
			assert(arg[i] == b);
		}
	}
	// dp with Monge cost and forbidden region: g[i] = min_{j<=i} h[j] + (i-j)^2
	rep(it,0,500) {
		int n = (int)rnd(1, 60);
		vector<ll> h(n);
		for (auto& x : h) x = rnd(0, 100);
		const ll INF = 1e18;
		auto f = [&](int i, int j) { return j > i ? INF + j - i : h[j] + (ll)(i - j) * (i - j); };
		vi arg = smawk(n, n, f);
		rep(i,0,n) {
			int b = 0;
			rep(j,0,n) if (f(i, j) < f(i, b)) b = j;
			assert(arg[i] == b);
		}
	}
	int n = 1000000; vector<ll> x(n), y(n);
	for (auto& v : x) v = rnd(0, 1e9);
	for (auto& v : y) v = rnd(0, 1e9);
	sort(all(x)), sort(all(y));
	ll calls = 0;
	vi arg = smawk(n, n, [&](int i, int j) { calls++; ll d = x[i] - y[j]; return d * d + j % 7; });
	ll h = 0;
	rep(i,0,n) h += arg[i];
	cout << h % 2 << " calls/n=" << calls / n << " OK" << endl;
}
