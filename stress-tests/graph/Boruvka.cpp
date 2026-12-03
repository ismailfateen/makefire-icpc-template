#include "../utilities/template.h"
#include "../utilities/random.h"

mt19937 rng(7);
template<class V> void shuf(V& v) { shuffle(all(v), rng); }

#include "../../content/graph/Boruvka.h"
#include "../../content/graph/Kruskal.h"
#include "../../content/graph/XorMST.h"

typedef vector<tuple<ll, int, int>> VE;

// Boruvka on an explicit edge list (generic hook, arbitrary ties)
pair<ll, vector<pii>> viaBoruvka(int n, const VE& ed) {
	return boruvka<ll>(n, [&](vi& comp, int k) {
		VE best(k, {LLONG_MAX, -1, -1});
		vi ord(sz(ed)); iota(all(ord), 0); shuf(ord);
		for (int i : ord) {
			auto [w, a, b] = ed[i];
			if (comp[a] == comp[b]) continue;
			if (w < get<0>(best[comp[a]])) best[comp[a]] = {w, a, b};
			if (w < get<0>(best[comp[b]])) best[comp[b]] = {w, b, a};
		}
		VE r;
		for (auto& t : best) if (get<1>(t) >= 0) r.push_back(t);
		shuf(r);
		return r;
	});
}

// XOR-MST via Boruvka with a binary trie hook; returns edges too
pair<ll, vector<pii>> xorBoruvka(const vector<ll>& a, int B) {
	int n = sz(a);
	vector<array<int, 2>> ch(1, {0, 0});
	vector<vi> path(n);
	rep(i, 0, n) {
		int x = 0; path[i].push_back(0);
		for (int b = B - 1; b >= 0; b--) {
			int t = a[i] >> b & 1;
			if (!ch[x][t]) ch[x][t] = sz(ch), ch.push_back({0, 0});
			x = ch[x][t]; path[i].push_back(x);
		}
	}
	vi v1(sz(ch)), v2(sz(ch)); // some vertex / one of another comp
	return boruvka<ll>(n, [&](vi& comp, int k) {
		fill(all(v1), -1), fill(all(v2), -1);
		rep(i, 0, n) for (int x : path[i]) {
			if (v1[x] < 0) v1[x] = i;
			else if (v2[x] < 0 && comp[v1[x]] != comp[i]) v2[x] = i;
		}
		VE best(k, {LLONG_MAX, -1, -1});
		rep(i, 0, n) {
			int c = comp[i], x = 0; ll w = 0;
			auto ok = [&](int y) {
				return y && (comp[v1[y]] != c || v2[y] >= 0);
			};
			if (!(comp[v1[0]] != c || v2[0] >= 0)) continue;
			for (int b = B - 1; b >= 0; b--) {
				int t = a[i] >> b & 1;
				if (ok(ch[x][t])) x = ch[x][t];
				else x = ch[x][!t], w |= 1LL << b;
			}
			int j = comp[v1[x]] != c ? v1[x] : v2[x];
			assert(j >= 0 && comp[j] != c && (a[i] ^ a[j]) == w);
			if (w < get<0>(best[c])) best[c] = {w, i, j};
		}
		VE r;
		for (auto& t : best) if (get<1>(t) >= 0) r.push_back(t);
		return r;
	});
}

ll primXor(const vector<ll>& a) {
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

void checkForest(int n, const vector<pii>& es, int expect) {
	UF uf(n);
	for (auto [a, b] : es) assert(uf.join(a, b));
	assert(sz(es) == expect);
}

int main(int argc, char** argv) {
	srand(12345);
	bool sanOnly = argc > 1;
	// generic hook vs Kruskal
	rep(it, 0, 30000) {
		int n = randIncl(0, 12);
		int m = n ? randIncl(0, 30) : 0;
		int W = randIncl(1, it % 3 ? 4 : 1000);
		VE ed;
		if (it % 10 == 0) { // complete graph
			rep(i, 0, n) rep(j, 0, i) ed.emplace_back(randIncl(1, W), i, j);
		} else rep(i, 0, m) {
			int a = randRange(n), b = randRange(n);
			ed.emplace_back(randIncl(-W, W), a, b); // self-loops, multi
		}
		auto [w1, e1] = kruskal(n, ed);
		auto [w2, e2] = viaBoruvka(n, ed);
		assert(w1 == w2);
		checkForest(n, e2, sz(e1));
		// edges must exist with consistent weights: recompute weight
		map<pii, multiset<ll>> mp;
		for (auto [w, a, b] : ed) mp[minmax(a, b)].insert(w);
		ll s = 0;
		for (auto [a, b] : e2) {
			auto& st = mp[minmax(a, b)]; assert(sz(st));
			s += *st.begin(); st.erase(st.begin());
		}
		assert(s == w2);
	}
	cout << "generic vs kruskal ok" << endl;
	rep(it, 0, 20000) {
		int n = randIncl(0, 40), B = randIncl(1, 6);
		vector<ll> a(n);
		for (auto& x : a) x = randRange(1 << B);
		ll p = primXor(a);
		assert(xorMST(a, B) == p);
		auto [w, es] = xorBoruvka(a, B);
		assert(w == p);
		checkForest(n, es, max(n - 1, 0));
		ll s = 0;
		for (auto [u, v] : es) s += a[u] ^ a[v];
		assert(s == p);
	}
	cout << "xor small vs prim ok" << endl;
	rep(it, 0, 20) {
		int n = 2000; vector<ll> a(n);
		for (auto& x : a) x = randRange(1 << 30);
		ll p = primXor(a);
		assert(xorMST(a, 30) == p && xorBoruvka(a, 30).first == p);
	}
	cout << "xor n=2000 vs prim ok" << endl;
	if (sanOnly) { cout << "Tests passed!" << endl; return 0; }
	{
		int n = 200000; vector<ll> a(n);
		for (auto& x : a) x = randRange(1 << 30);
		auto t0 = clock();
		ll r1 = xorMST(a, 30);
		double t1 = (double)(clock() - t0) / CLOCKS_PER_SEC;
		t0 = clock();
		ll r2 = xorBoruvka(a, 30).first;
		double t2 = (double)(clock() - t0) / CLOCKS_PER_SEC;
		assert(r1 == r2);
		cout << "n=2e5 xorMST " << t1 << "s, boruvka+trie hook "
			<< t2 << "s" << endl;
		// adversarial for xorCross: values sharing many patterns
		rep(i, 0, n) a[i] = (ll)i * 5 % (1 << 18) << 12 | (i & 4095);
		t0 = clock();
		r1 = xorMST(a, 30);
		cout << "n=2e5 structured xorMST "
			<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
		assert(r1 == xorBoruvka(a, 30).first);
	}
	{ // generic hook on a sparse explicit graph, timing
		int n = 200000; VE ed;
		rep(i, 0, 400000) ed.emplace_back(randIncl(1, 1000000000),
			randRange(n), randRange(n));
		rep(i, 1, n) ed.emplace_back(2000000000, i - 1, i);
		auto t0 = clock();
		auto [w, es] = boruvka<ll>(n, [&](vi& comp, int k) {
			VE best(k, {LLONG_MAX, -1, -1});
			for (auto [w, a, b] : ed) if (comp[a] != comp[b]) {
				best[comp[a]] = min(best[comp[a]], {w, a, b});
				best[comp[b]] = min(best[comp[b]], {w, b, a});
			}
			VE r;
			for (auto& t : best) if (get<1>(t) >= 0) r.push_back(t);
			return r;
		});
		cout << "n=2e5 m=6e5 explicit boruvka "
			<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
		assert(w == kruskal(n, ed).first && sz(es) == n - 1);
	}
	cout << "Tests passed!" << endl;
}
