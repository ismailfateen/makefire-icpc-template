#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/Eppstein.h"
#include "../../content/graph/KShortestWalks.h"

int main() {
	rep(it,0,20000) {
		int n = (int)rnd(1, 7), m = (int)rnd(0, 14), k = (int)rnd(0, 30);
		int W = (int)rnd(0, 1) ? 3 : 20;
		vector<vector<pii>> g(n);
		rep(i,0,m) g[rnd(0, n - 1)].push_back({(int)rnd(0, n - 1), (int)rnd(0, W)});
		int s = (int)rnd(0, n - 1), t = (int)rnd(0, n - 1);
		auto a = eppstein(g, s, t, k);
		auto b = k ? kShortest(g, s, k)[t] : vector<ll>();
		assert(a == b);
	}
	{
		int n = 100000, m = 300000, k = 300000;
		vector<vector<pii>> g(n);
		rep(i,0,m) g[rnd(0, n - 1)].push_back({(int)rnd(0, n - 1), (int)rnd(0, 1e9)});
		rep(i,0,n - 1) g[i].push_back({i + 1, (int)rnd(0, 1e9)});
		auto a = eppstein(g, 0, n - 1, k);
		assert(sz(a) == k && is_sorted(all(a)));
	}
	cout << "OK" << endl;
}
