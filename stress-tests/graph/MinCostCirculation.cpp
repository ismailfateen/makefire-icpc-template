#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include <bits/extc++.h>
#include "../../content/graph/MinCostCirculation.h"

int n, m;
vector<array<ll, 5>> E;
ll brute() {
	vector<ll> f(m); ll best = INF;
	auto go = [&](int i, auto& self) -> void {
		if (i == m) {
			vector<ll> b(n); ll c = 0;
			rep(j,0,m) b[E[j][0]] -= f[j], b[E[j][1]] += f[j], c += f[j] * E[j][4];
			rep(v,0,n) if (b[v]) return;
			best = min(best, c);
			return;
		}
		for (f[i] = E[i][2]; f[i] <= E[i][3]; f[i]++) self(i + 1, self);
	};
	go(0, go);
	return best;
}

int main() {
	int feas = 0;
	rep(it,0,30000) {
		n = (int)rnd(1, 5); m = (int)rnd(0, 7);
		E.clear();
		rep(i,0,m) {
			ll lo = rnd(0, 3) == 0 ? rnd(0, 2) : 0, hi = lo + rnd(0, 2);
			E.push_back({rnd(0, n - 1), rnd(0, n - 1), lo, hi, rnd(-5, 5)});
		}
		ll b = brute();
		auto [c, fl] = minCostCirc(n, E);
		assert(b == c);
		if (b == INF) continue;
		feas++;
		vector<ll> bal(n); ll cc = 0;
		rep(j,0,m) {
			assert(E[j][2] <= fl[j] && fl[j] <= E[j][3]);
			bal[E[j][0]] -= fl[j], bal[E[j][1]] += fl[j], cc += fl[j] * E[j][4];
		}
		rep(v,0,n) assert(!bal[v]);
		assert(cc == c);
	}
	{
		n = 300; E.clear();
		rep(i,0,3000) {
			ll lo = rnd(0, 2);
			E.push_back({rnd(0, n - 1), rnd(0, n - 1), lo, lo + rnd(0, 20), rnd(-100, 100)});
		}
		rep(i,0,n) E.push_back({i, (i + 1) % n, 0, 1000, 1000}), E.push_back({(i + 1) % n, i, 0, 1000, 1000});
		auto [c, fl] = minCostCirc(n, E);
		assert(c != INF);
	}
	cout << "OK " << feas << endl;
}
