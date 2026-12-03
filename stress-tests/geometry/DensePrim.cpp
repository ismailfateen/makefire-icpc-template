#include "../utilities/template.h"

#include "../../content/geometry/DensePrim.h"
#include "../../content/geometry/Point.h"
#include "../../content/graph/Kruskal.h"

mt19937_64 rng(2);
ll R(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

// par must describe a spanning tree whose weight is tot
template<class T, class F> void checkTree(int n, const vi& par, T tot, F w, double tol) {
	assert(sz(par) == n);
	if (!n) { assert(tot == 0); return; }
	assert(par[0] == -1);
	UF uf(n); T s = 0;
	rep(i, 1, n) {
		assert(0 <= par[i] && par[i] < n && par[i] != i);
		assert(uf.join(i, par[i]));
		s += w(i, par[i]);
	}
	assert(abs((double)(s - tot)) <= tol);
}

int main() {
	// integer weights with many ties vs Kruskal
	rep(it, 0, 30000) {
		int n = R(0, 40);
		ll M = it % 3 == 0 ? 3 : it % 3 == 1 ? 100 : (ll)1e12;
		vector<vector<ll>> W(n, vector<ll>(n));
		vector<tuple<ll, int, int>> ed;
		rep(i, 0, n) rep(j, i + 1, n) W[i][j] = W[j][i] = R(it % 5 == 0 ? -M : 0, M), ed.emplace_back(W[i][j], i, j);
		auto w = [&](int i, int j) { assert(i != j); return W[i][j]; };
		auto [tot, par] = densePrim<ll>(n, w);
		auto [kt, used] = kruskal(n, ed);
		assert(tot == kt && (n == 0 || sz(used) == n - 1));
		checkTree(n, par, tot, w, 0);
	}
	cout << "integer weights ok" << endl;
	// Euclidean on points (incl. duplicates / collinear) vs Kruskal
	rep(it, 0, 300) {
		int n = R(1, 400);
		ll C = it % 3 == 0 ? 3 : 1000000;
		vector<Point<double>> p(n);
		for (auto& q : p) q = Point<double>(R(-C, C), it % 4 == 0 ? 0 : R(-C, C));
		auto w = [&](int i, int j) { return (p[i] - p[j]).dist(); };
		auto [tot, par] = densePrim<double>(n, w);
		vector<tuple<double, int, int>> ed;
		rep(i, 0, n) rep(j, i + 1, n) ed.emplace_back(w(i, j), i, j);
		auto [kt, used] = kruskal(n, ed);
		assert(abs(tot - kt) <= 1e-9 * max(1.0, kt));
		checkTree(n, par, tot, w, 1e-9 * max(1.0, kt));
		// MST under dist2 (ll, exact) is the same tree weight-wise
		vector<Point<ll>> pl(n);
		rep(i, 0, n) pl[i] = Point<ll>((ll)p[i].x, (ll)p[i].y);
		auto [t2, par2] = densePrim<ll>(n, [&](int i, int j) { return (pl[i] - pl[j]).dist2(); });
		double s = 0;
		rep(i, 1, n) s += w(i, par2[i]);
		assert(abs(s - kt) <= 1e-9 * max(1.0, kt));
	}
	cout << "euclidean ok" << endl;
	// timing n = 5000
	int n = 5000;
	vector<Point<double>> p(n);
	for (auto& q : p) q = Point<double>(R(-1e9, 1e9), R(-1e9, 1e9));
	auto t0 = chrono::steady_clock::now();
	auto [tot, par] = densePrim<double>(n, [&](int i, int j) { return (p[i] - p[j]).dist(); });
	double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	cout << "n=5000 euclidean: " << tot << " in " << ms << " ms" << endl;
	n = 10000; p.resize(n);
	for (auto& q : p) q = Point<double>(R(-1e9, 1e9), R(-1e9, 1e9));
	t0 = chrono::steady_clock::now();
	auto r2 = densePrim<double>(n, [&](int i, int j) { return (p[i] - p[j]).dist(); });
	ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	cout << "n=10000 euclidean: " << r2.first << " in " << ms << " ms" << endl;
	cout << "Tests passed!" << endl;
}
