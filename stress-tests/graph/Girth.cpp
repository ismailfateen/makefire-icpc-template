#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/Girth.h"

// odd-girth variant described in the header (one-line change)
int oddGirth(int n, const vector<pii>& ed) {
	vector<vector<pii>> g(n);
	rep(i,0,sz(ed)) {
		auto [a, b] = ed[i];
		g[a].push_back({b, i}), g[b].push_back({a, i});
	}
	int best = INT_MAX; vi d(n), q;
	rep(s,0,n) {
		fill(all(d), -1), d[s] = 0, q = {s};
		rep(i,0,sz(q)) {
			int u = q[i];
			if (2 * d[u] >= best) break;
			for (auto [v, e] : g[u]) {
				if (d[v] < 0) d[v] = d[u] + 1, q.push_back(v);
				else if (d[u] == d[v]) best = min(best, 2 * d[u] + 1);
			}
		}
	}
	return best;
}

// brute: enumerate all simple cycles (by edge ids), min length / weight
struct Brute {
	int n, s; bool dir; vector<array<ll,3>> ed;
	vector<vector<pii>> g; vector<bool> onp, used;
	ll bestW, bestOddL; int bestL;
	void dfs(int u, int len, ll w) {
		for (auto [v, e] : g[u]) {
			if (used[e]) continue;
			if (v == s) {
				bestL = min(bestL, len + 1);
				bestW = min(bestW, w + ed[e][2]);
				if ((len + 1) % 2) bestOddL = min(bestOddL, (ll)len + 1);
			} else if (!onp[v] && v > s) { // s = min vertex of cycle
				onp[v] = used[e] = 1;
				dfs(v, len + 1, w + ed[e][2]);
				onp[v] = used[e] = 0;
			}
		}
	}
	void run() {
		g.assign(n, {}); onp.assign(n, 0); used.assign(sz(ed), 0);
		rep(i,0,sz(ed)) {
			g[ed[i][0]].push_back({(int)ed[i][1], i});
			if (!dir) g[ed[i][1]].push_back({(int)ed[i][0], i});
		}
		bestL = INT_MAX, bestW = INF, bestOddL = INT_MAX;
		for (s = 0; s < n; s++) onp[s] = 1, dfs(s, 0, 0), onp[s] = 0;
	}
};

double secs(clock_t t0) { return (double)(clock() - t0) / CLOCKS_PER_SEC; }

int main(int argc, char** argv) {
	srand(777);
	int iters = argc > 1 ? atoi(argv[1]) : 40000;
	int cnt[3] = {};
	rep(it,0,iters) {
		int n = randIncl(0, 7);
		int m = n ? randIncl(0, 12) : 0;
		bool dir = randBool(), loops = rand() % 3 == 0;
		bool multi = rand() % 3 == 0, zero = randBool();
		int mode = rand() % 4; // 3: complete graph
		vector<array<ll,3>> ed; set<pii> seen;
		if (mode == 3) {
			rep(i,0,n) rep(j,0,n) if (i != j && (dir || i < j))
				ed.push_back({i, j, randIncl(zero ? 0 : 1, 9)});
		} else rep(i,0,m) {
			int a = randRange(n), b = randRange(n);
			if (a == b && !loops) continue;
			pii k = dir ? pii(a, b) : pii(minmax(a, b));
			if (!multi && !seen.insert(k).second) continue;
			ed.push_back({a, b, randIncl(zero ? 0 : 1, 9)});
		}
		shuffle(all(ed), mt19937(it));
		Brute br{n, 0, dir, ed}; br.run();
		vector<pii> e1; vector<tuple<int,int,ll>> e2;
		for (auto& e : ed) {
			e1.push_back({(int)e[0], (int)e[1]});
			e2.push_back({(int)e[0], (int)e[1], e[2]});
		}
		int g1 = girth(n, e1, dir);
		ll g2 = minCycle(n, e2, dir);
		assert(g1 == br.bestL);
		assert(g2 == br.bestW);
		if (!dir) assert(oddGirth(n, e1) == br.bestOddL);
		cnt[g1 == INT_MAX ? 0 : g1 <= 2 ? 1 : 2]++;
	}
	cout << "brute ok (acyclic " << cnt[0] << ", len<=2 " << cnt[1]
		<< ", len>=3 " << cnt[2] << ")" << endl;
	// larger cross-check: unit weights => minCycle == girth
	rep(it,0,300) {
		int n = randIncl(1, 60), m = randIncl(0, 90);
		bool dir = randBool();
		vector<pii> e1; vector<tuple<int,int,ll>> e2;
		rep(i,0,m) {
			int a = randRange(n), b = randRange(n);
			if (a == b) continue;
			e1.push_back({a, b}), e2.push_back({a, b, 1});
		}
		ll a = girth(n, e1, dir), b = minCycle(n, e2, dir);
		assert(a == INT_MAX ? b == INF : a == b);
	}
	cout << "unit-weight cross-check ok" << endl;
	if (argc > 1) { cout << "Tests passed!" << endl; return 0; }
	int N = 5000;
	auto timeIt = [&](const char* name, vector<pii> e1, bool dir) {
		vector<tuple<int,int,ll>> e2;
		for (auto [a, b] : e1) e2.push_back({a, b, randIncl(1, 1000)});
		auto t0 = clock(); int r1 = girth(N, e1, dir);
		double t1 = secs(t0); t0 = clock();
		ll r2 = minCycle(N, e2, dir);
		cout << name << (dir ? " dir" : " undir") << " girth=" << r1
			<< " " << t1 << "s, minCycle=" << r2 << " " << secs(t0)
			<< "s" << endl;
	};
	for (int dir : {0, 1}) {
		vector<pii> tree, cyc, rnd;
		rep(i,1,N) tree.push_back({randRange(i), i});
		timeIt("tree(acyclic,m=n-1)", tree, dir);
		rep(i,0,N) cyc.push_back({i, (i + 1) % N});
		timeIt("one 5000-cycle", cyc, dir);
		rep(i,0,N) {
			int a = randRange(N), b = randRange(N);
			if (a != b) rnd.push_back({a, b});
		}
		timeIt("random no-loop m~5000", rnd, dir);
	}
	cout << "Tests passed!" << endl;
	return 0;
}
