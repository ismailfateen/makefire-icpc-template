#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/KruskalTree.h"

// brute: nodes reachable from v using edges <= x
vector<bool> reach(int n, vector<tuple<ll,int,int>>& ed, int v, ll x) {
	vector<bool> vis(n); vis[v] = 1;
	bool ch = 1;
	while (ch) {
		ch = 0;
		for (auto [w, a, b] : ed) if (w <= x && vis[a] != vis[b])
			vis[a] = vis[b] = 1, ch = 1;
	}
	return vis;
}

void check(int n, vector<tuple<ll,int,int>> ed) {
	KruskalTree kt(n, ed);
	// structure checks
	int roots = 0;
	rep(u, 0, kt.N) if (kt.jmp[0][u] == u) roots++;
	{
		// components count = roots
		vector<bool> seen(n); int comps = 0;
		rep(v, 0, n) if (!seen[v]) {
			comps++;
			auto r = reach(n, ed, v, LLONG_MAX);
			rep(i, 0, n) if (r[i]) seen[i] = 1;
		}
		assert(comps == roots && kt.N == n + (n - comps));
	}
	vi isOrd(n);
	rep(i, 0, n) isOrd[kt.ord[i]]++;
	rep(i, 0, n) assert(isOrd[i] == 1 && kt.ord[kt.L[i]] == i);
	set<ll> ws = {LLONG_MIN / 2, LLONG_MAX / 2};
	for (auto [w, a, b] : ed) ws.insert(w), ws.insert(w - 1), ws.insert(w + 1);
	rep(v, 0, n) for (ll x : ws) {
		auto r = reach(n, ed, v, x);
		int u = kt.top(v, x);
		assert(u >= 0 && u < kt.N);
		assert(kt.val[u] <= x);
		if (kt.jmp[0][u] != u) assert(kt.val[kt.jmp[0][u]] > x);
		int c = 0;
		rep(i, 0, n) c += r[i];
		assert(c == kt.cnt[u]);
		rep(i, kt.L[u], kt.L[u] + kt.cnt[u]) assert(r[kt.ord[i]]);
	}
	// bottleneck via brute minimax (Floyd-like)
	const ll BIG = LLONG_MAX;
	vector<vector<ll>> mm(n, vector<ll>(n, BIG));
	rep(i, 0, n) mm[i][i] = LLONG_MIN;
	for (auto [w, a, b] : ed) if (a != b) {
		mm[a][b] = min(mm[a][b], w), mm[b][a] = min(mm[b][a], w);
	}
	rep(k, 0, n) rep(i, 0, n) rep(j, 0, n)
		if (mm[i][k] != BIG && mm[k][j] != BIG)
			mm[i][j] = min(mm[i][j], max(mm[i][k], mm[k][j]));
	rep(a, 0, n) rep(b, 0, n) {
		assert(kt.bottleneck(a, b) == mm[a][b]);
		// also: threshold check
		if (a != b && mm[a][b] != BIG) {
			assert(reach(n, ed, a, mm[a][b])[b]);
			assert(!reach(n, ed, a, mm[a][b] - 1)[b]);
		}
	}
}

int main() {
	srand(12345);
	check(1, {});
	check(1, {{5, 0, 0}});
	check(2, {});
	check(2, {{3, 0, 1}, {3, 0, 1}, {-2, 1, 0}});
	rep(it, 0, 30000) {
		int n = randIncl(1, 12);
		int m = randIncl(0, 3 * n);
		int W = randIncl(1, 6);
		vector<tuple<ll,int,int>> ed;
		rep(i, 0, m) ed.emplace_back(randIncl(-W, W), randRange(n), randRange(n));
		check(n, ed);
	}
	cout << "brute ok" << endl;
	// timing
	int n = 200000, m = 200000;
	vector<tuple<ll,int,int>> ed;
	rep(i, 1, n) ed.emplace_back(randIncl(1, 1000000000), i, randRange(i));
	rep(i, n - 1, m) ed.emplace_back(randIncl(1, 1000000000), randRange(n), randRange(n));
	// path-shaped worst case too
	vector<tuple<ll,int,int>> ed2;
	rep(i, 1, n) ed2.emplace_back(i, i - 1, i);
	for (auto* E : {&ed, &ed2}) {
		auto t0 = clock();
		KruskalTree kt(n, *E);
		ll s = 0;
		rep(q, 0, 200000) {
			int v = randRange(n);
			int u = kt.top(v, randIncl(1, 1000000000));
			s += kt.cnt[u] + kt.bottleneck(v, randRange(n));
		}
		cout << "time " << (double)(clock() - t0) / CLOCKS_PER_SEC << "s chk " << s << endl;
	}
	cout << "Tests passed!" << endl;
}
