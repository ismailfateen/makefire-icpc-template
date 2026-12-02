#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/DynamicConnectivity.h"

int main() {
	rep(it, 0, 2000) {
		int n = rnd(1, 10), q = rnd(0, 60);
		vector<array<int, 3>> ops; multiset<pii> cur;
		rep(i, 0, q) {
			int t = rnd(0, 2);
			if (t == 1 && cur.empty()) t = 0;
			if (t == 0) { int u = rnd(0, n - 1), v = rnd(0, n - 1); ops.push_back({0, u, v}); cur.insert({u, v}); }
			else if (t == 1) { auto x = *next(cur.begin(), rnd(0, sz(cur) - 1)); cur.erase(cur.find(x));
				if (rnd(0, 1)) swap(x.first, x.second); ops.push_back({1, x.first, x.second}); }
			else ops.push_back({2, (int)rnd(0, n - 1), (int)rnd(0, n - 1)});
		}
		vi res = dynCon(n, ops);
		multiset<pii> E;
		rep(i, 0, sz(ops)) {
			auto [t, u, v] = ops[i];
			if (t == 0) E.insert({min(u, v), max(u, v)});
			else if (t == 1) E.erase(E.find({min(u, v), max(u, v)}));
			else {
				vi p(n); iota(all(p), 0);
				function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
				for (auto [a, b] : E) p[f(a)] = f(b);
				assert(res[i] == (f(u) == f(v)));
				continue;
			}
			assert(res[i] == -1);
		}
	}
	int n = 100000, q = 300000; vector<array<int, 3>> ops; vector<pii> cur;
	rep(i, 0, q) {
		int t = rnd(0, 2);
		if (t == 1 && cur.empty()) t = 0;
		if (t == 0) { int u = rnd(0, n - 1), v = rnd(0, n - 1); ops.push_back({0, u, v}); cur.push_back({u, v}); }
		else if (t == 1) { int k = rnd(0, sz(cur) - 1); swap(cur[k], cur.back()); ops.push_back({1, cur.back().first, cur.back().second}); cur.pop_back(); }
		else ops.push_back({2, (int)rnd(0, n - 1), (int)rnd(0, n - 1)});
	}
	auto t = clock(); dynCon(n, ops);
	printf("big: %.3fs\n", (double)(clock() - t) / CLOCKS_PER_SEC);
	puts("DynCon OK");
}
