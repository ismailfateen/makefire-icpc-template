#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/StrongOrientation.h"
#include "../../content/graph/SCC.h"

int sccCount(int n, vector<pii>& ed, vector<bool>& rev) {
	vector<vi> g(n);
	rep(i, 0, sz(ed)) {
		auto [a, b] = ed[i];
		if (rev[i]) swap(a, b);
		g[a].push_back(b);
	}
	scc(g, [](vi&) {});
	return ncomps;
}

int bruteSCC(int n, vector<pii>& ed, int mask) { // reachability closure
	vector<vector<bool>> r(n, vector<bool>(n));
	rep(i, 0, n) r[i][i] = 1;
	rep(i, 0, sz(ed)) {
		auto [a, b] = ed[i];
		if (mask >> i & 1) swap(a, b);
		r[a][b] = 1;
	}
	rep(k, 0, n) rep(i, 0, n) rep(j, 0, n)
		if (r[i][k] && r[k][j]) r[i][j] = 1;
	int c = 0;
	rep(i, 0, n) {
		bool first = 1;
		rep(j, 0, i) if (r[i][j] && r[j][i]) first = 0;
		c += first;
	}
	return c;
}

void timeIt(const char* name, int n, vector<pii> ed) {
	auto t0 = clock();
	StrongOrient so(n, ed);
	double t = (double)(clock() - t0) / CLOCKS_PER_SEC;
	assert(sccCount(n, ed, so.rev) == so.cnt);
	cout << name << " n=" << n << " m=" << sz(ed) << " cnt=" << so.cnt
		<< " " << t << "s" << endl;
}

int main(int argc, char** argv) {
	srand(31337);
	bool san = argc > 1;
	rep(it, 0, 8000) {
		int n = randIncl(1, 6), m = randIncl(0, 9);
		vector<pii> ed(m);
		for (auto& [a, b] : ed) {
			a = randRange(n), b = randRange(n);
			if (it % 4 == 0 && a == b) b = (a + 1) % n; // fewer loops
		}
		StrongOrient so(n, ed);
		int best = INT_MAX;
		rep(mask, 0, 1 << m) best = min(best, bruteSCC(n, ed, mask));
		assert(so.cnt == best);
		int mine = 0;
		rep(i, 0, m) mine |= so.rev[i] << i;
		assert(bruteSCC(n, ed, mine) == best);
		assert(sccCount(n, ed, so.rev) == best);
	}
	cout << "brute ok" << endl;
	if (san) { cout << "Tests passed!" << endl; return 0; }
	int n = 200000;
	{
		vector<pii> ed; // cycle + chords: bridgeless, answer 1
		rep(i, 0, n) ed.push_back({i, (i + 1) % n});
		rep(i, 0, n) ed.push_back({randRange(n), randRange(n)});
		timeIt("cycle+chords", n, ed);
		assert(StrongOrient(n, ed).cnt == 1);
	}
	{
		vector<pii> ed;
		rep(i, 0, 2 * n) ed.push_back({randRange(n), randRange(n)});
		timeIt("random", n, ed);
	}
	{
		vector<pii> ed; // path: all bridges, n SCCs
		rep(i, 1, n) ed.push_back({i - 1, i});
		timeIt("path", n, ed);
		assert(StrongOrient(n, ed).cnt == n);
	}
	cout << "Tests passed!" << endl;
}
