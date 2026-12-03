#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/SmallToLarge.h"

void collect(int u, int p, vector<vi>& g, vi& col, set<int>& s) {
	s.insert(col[u]);
	for (int v : g[u]) if (v != p) collect(v, u, g, col, s);
}

double run(int n, vector<vi>& g, vi& col, vi& ans) {
	auto t0 = clock();
	S.assign(n, {}); ans.assign(n, 0);
	dfs(0, -1, g, col, ans);
	return (double)(clock() - t0) / CLOCKS_PER_SEC;
}

int main(int argc, char** argv) {
	srand(808);
	if (argc < 2) {
		rep(it, 0, 30000) {
			int n = randIncl(1, 15), C = randIncl(1, n + 1);
			vector<vi> g(n);
			rep(i, 1, n) {
				int p = randRange(i);
				g[p].push_back(i), g[i].push_back(p);
			}
			vi col(n), ans;
			rep(i, 0, n) col[i] = randRange(C) * 1000003 - 5; // large / negative
			run(n, g, col, ans);
			rep(u, 0, n) {
				int p = -1; // find parent by BFS from 0
				vi par(n, -2), q{0}; par[0] = -1;
				rep(i, 0, sz(q)) for (int y : g[q[i]]) if (par[y] == -2)
					par[y] = q[i], q.push_back(y);
				p = par[u];
				set<int> s; collect(u, p, g, col, s);
				assert(ans[u] == sz(s));
			}
		}
		cout << "brute ok" << endl;
	}
	int n = 200000;
	for (int C : {n, 2, n / 10}) {
		vector<vi> g(n); vi col(n), ans;
		rep(i, 1, n) g[i - 1].push_back(i), g[i].push_back(i - 1); // path
		rep(i, 0, n) col[i] = randRange(C);
		double t = run(n, g, col, ans);
		cout << "path n=2e5 colors " << C << ": " << t << "s ans0=" << ans[0] << endl;
	}
	{
		vector<vi> g(n); vi col(n), ans;
		rep(i, 1, n) { int p = randRange(i); g[p].push_back(i), g[i].push_back(p); }
		rep(i, 0, n) col[i] = randRange(n);
		cout << "random tree n=2e5: " << run(n, g, col, ans) << "s" << endl;
	}
	{ // caterpillar/binary-ish: heavy merging
		vector<vi> g(n); vi col(n), ans;
		rep(i, 1, n) { int p = (i - 1) / 2; g[p].push_back(i), g[i].push_back(p); }
		rep(i, 0, n) col[i] = i;
		cout << "binary tree n=2e5 all distinct: " << run(n, g, col, ans) << "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
