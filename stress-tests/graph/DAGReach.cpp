#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/DAGReach.h"

vector<vector<bool>> brute(vector<vi>& g) {
	int n = sz(g);
	vector<vector<bool>> r(n, vector<bool>(n));
	rep(s, 0, n) {
		vi q{s}; r[s][s] = 1;
		rep(i, 0, sz(q)) for (int v : g[q[i]]) if (!r[s][v])
			r[s][v] = 1, q.push_back(v);
	}
	return r;
}

vector<vi> gen(int n, int m, int type) {
	vector<vi> g(n);
	if (!n) return g;
	vi perm(n); iota(all(perm), 0);
	shuffle(all(perm), mt19937(rand()));
	rep(i, 0, m) {
		int a = randRange(n), b = randRange(n);
		if (type == 0) { // DAG w.r.t. random order
			if (a == b) continue;
			if (a > b) swap(a, b);
			a = perm[a], b = perm[b];
		}
		g[a].push_back(b); // type 1: anything (loops, cycles, multi)
	}
	if (type == 2) // long chain of small cycles
		rep(i, 0, n) g[i].push_back((i + 1) % n), g[i].push_back(i / 2);
	return g;
}

void timeIt(const char* name, vector<vi> g, int q) {
	int n = sz(g); vector<pii> qs(q);
	for (auto& [a, b] : qs) a = randRange(n), b = randRange(n);
	auto t0 = clock();
	auto [cnt, ans] = dagReach(g, qs);
	cout << name << " n=" << n << " q=" << q << " "
		<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	// spot check a few sources with BFS
	rep(it, 0, 20) {
		int s = randRange(n); vector<bool> vis(n); vi st{s}; vis[s] = 1;
		rep(i, 0, sz(st)) for (int v : g[st[i]]) if (!vis[v])
			vis[v] = 1, st.push_back(v);
		assert(cnt[s] == sz(st));
		rep(i, 0, q) if (qs[i].first == s) assert(ans[i] == vis[qs[i].second]);
	}
	rep(i, 0, 200) {
		auto [a, b] = qs[i]; vector<bool> vis(n); vi st{a}; vis[a] = 1;
		rep(j, 0, sz(st)) for (int v : g[st[j]]) if (!vis[v])
			vis[v] = 1, st.push_back(v);
		assert(ans[i] == vis[b]);
	}
}

int main(int argc, char** argv) {
	srand(99);
	bool san = argc > 1;
	rep(it, 0, 6000) {
		int n = it < 10 ? it % 3 : randIncl(0, 70);
		int m = n ? randIncl(0, 3 * n) : 0;
		auto g = gen(n, m, it % 3);
		vector<pii> qs;
		if (n) rep(i, 0, randIncl(0, 300))
			qs.push_back({randRange(n), randRange(n)});
		auto [cnt, ans] = dagReach(g, qs);
		auto r = brute(g);
		assert(sz(cnt) == n && sz(ans) == sz(qs));
		rep(v, 0, n) assert(cnt[v] == count(all(r[v]), true));
		rep(i, 0, sz(qs)) assert(ans[i] == r[qs[i].first][qs[i].second]);
	}
	cout << "brute ok" << endl;
	if (san) { cout << "Tests passed!" << endl; return 0; }
	int n = 50000;
	timeIt("random DAG m=5e4", gen(n, n, 0), 100000);
	timeIt("random DAG m=2e5", gen(n, 4 * n, 0), 100000);
	timeIt("random cyclic m=5e4", gen(n, n, 1), 100000);
	{
		vector<vi> g(n); // path: every node reaches all later ones
		rep(i, 0, n - 1) g[i].push_back(i + 1);
		timeIt("path", g, 100000);
	}
	cout << "Tests passed!" << endl;
}
