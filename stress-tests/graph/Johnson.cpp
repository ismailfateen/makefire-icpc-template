#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/Johnson.h"

int main() {
	int neg = 0;
	rep(it,0,20000) {
		int n = (int)rnd(0, 7), m = n ? (int)rnd(0, 15) : 0;
		vector<array<ll, 3>> E;
		ll lo = rnd(0, 2) ? -3 : -10;
		rep(i,0,m) E.push_back({rnd(0, n - 1), rnd(0, n - 1), rnd(lo, 20)});
		const ll I = LLONG_MAX / 4;
		vector<vector<ll>> d(n, vector<ll>(n, I));
		rep(i,0,n) d[i][i] = 0;
		for (auto [a, b, w] : E) d[a][b] = min(d[a][b], w);
		rep(k,0,n) rep(i,0,n) rep(j,0,n) if (d[i][k] < I && d[k][j] < I)
			d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
		bool nc = 0;
		rep(i,0,n) if (d[i][i] < 0) nc = 1;
		auto D = johnson(n, E);
		if (nc) { assert(D.empty()); neg++; continue; }
		assert(sz(D) == n);
		rep(i,0,n) rep(j,0,n) assert(D[i][j] == (d[i][j] == I ? LLONG_MAX : d[i][j]));
	}
	{
		int n = 1000, m = 20000;
		vector<array<ll, 3>> E;
		vector<ll> pot(n);
		rep(i,0,n) pot[i] = rnd(0, 1e9);
		rep(i,0,m) {
			ll a = rnd(0, n - 1), b = rnd(0, n - 1);
			E.push_back({a, b, rnd(0, 1e6) + pot[a] - pot[b]});
		}
		auto D = johnson(n, E);
		assert(sz(D) == n);
	}
	cout << "OK " << neg << endl;
}
