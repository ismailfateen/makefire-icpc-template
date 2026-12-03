#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/XorMST.h"

ll prim(const vector<ll>& a) {
	int n = sz(a); if (!n) return 0;
	vector<ll> d(n, LLONG_MAX); vector<bool> in(n); ll tot = 0;
	d[0] = 0;
	rep(it, 0, n) {
		int u = -1;
		rep(v, 0, n) if (!in[v] && (u < 0 || d[v] < d[u])) u = v;
		in[u] = 1; tot += d[u];
		rep(v, 0, n) if (!in[v]) d[v] = min(d[v], a[u] ^ a[v]);
	}
	return tot;
}

// independent: split on bit, cheapest cross edge by querying a trie
// built from the smaller half
struct Trie {
	vector<array<int, 2>> c{{0, 0}};
	void add(ll x, int B) {
		int v = 0;
		for (int b = B - 1; b >= 0; b--) {
			int t = x >> b & 1;
			if (!c[v][t]) c[v][t] = sz(c), c.push_back({0, 0});
			v = c[v][t];
		}
	}
	ll qry(ll x, int B) {
		int v = 0; ll r = 0;
		for (int b = B - 1; b >= 0; b--) {
			int t = x >> b & 1;
			if (c[v][t]) v = c[v][t];
			else v = c[v][!t], r |= 1LL << b;
		}
		return r;
	}
};
ll other(vector<ll> a, int b, int B) {
	if (sz(a) < 2 || b < 0) return 0;
	vector<ll> L, R;
	for (ll x : a) (x >> b & 1 ? R : L).push_back(x);
	ll r = other(L, b - 1, B) + other(R, b - 1, B);
	if (L.empty() || R.empty()) return r;
	if (sz(L) > sz(R)) swap(L, R);
	Trie t; for (ll x : L) t.add(x, B);
	ll best = LLONG_MAX;
	for (ll x : R) best = min(best, t.qry(x, B));
	return r + best;
}

int main(int argc, char** argv) {
	srand(777);
	bool san = argc > 1;
	rep(it, 0, 30000) {
		int n = it < 20 ? it % 3 : randIncl(0, 40), B = randIncl(1, 6);
		vector<ll> a(n);
		for (auto& x : a) x = randRange(1 << B);
		ll p = prim(a);
		assert(xorMST(a, B) == p && other(a, B - 1, B) == p);
		assert(xorMST(a, B + 3) == p); // larger B is fine
	}
	cout << "small vs prim ok" << endl;
	rep(it, 0, 10) {
		int n = 2000; vector<ll> a(n);
		for (auto& x : a) x = randRange(1 << 30);
		assert(xorMST(a, 30) == prim(a));
	}
	{ // B = 60
		vector<ll> a(500);
		for (auto& x : a) x = (ll)(randU64() >> 4);
		assert(xorMST(a, 60) == prim(a));
	}
	cout << "n=2000 B=30 and n=500 B=60 vs prim ok" << endl;
	if (san) { cout << "Tests passed!" << endl; return 0; }
	int n = 200000;
	rep(type, 0, 3) {
		vector<ll> a(n);
		rep(i, 0, n) a[i] = type == 0 ? randRange(1 << 30)
			: type == 1 ? (ll)i * 5 % (1 << 18) << 12 | (i & 4095)
			: randRange(1 << 18) << 12; // low bits all equal
		auto t0 = clock();
		ll r = xorMST(a, 30);
		double t = (double)(clock() - t0) / CLOCKS_PER_SEC;
		assert(r == other(a, 29, 30));
		cout << "n=2e5 type " << type << " " << t << "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
