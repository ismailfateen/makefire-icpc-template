#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/BipartiteEdgeColoring.h"

// checks proper coloring with colors exactly 0..D-1 (D = max degree)
void check(int L, int R, const vector<pii>& ed, const vi& col) {
	int m = sz(ed), D = 0; vi deg(L + R);
	for (auto [a, b] : ed) D = max({D, ++deg[a], ++deg[L + b]});
	assert(sz(col) == m);
	vector<set<int>> seen(L + R); set<int> used;
	rep(i,0,m) {
		assert(0 <= col[i] && col[i] < D);
		assert(seen[ed[i].first].insert(col[i]).second);
		assert(seen[L + ed[i].second].insert(col[i]).second);
		used.insert(col[i]);
	}
	assert(sz(used) == D); // a max-degree vertex sees all D colors
}

vector<pii> randMulti(int L, int R, int m) {
	vector<pii> ed;
	if (!L || !R) return ed;
	rep(i,0,m) ed.push_back({randRange(L), randRange(R)});
	return ed;
}

double secs(clock_t t0) { return (double)(clock() - t0) / CLOCKS_PER_SEC; }

void timeIt(const char* name, int L, int R, const vector<pii>& ed) {
	auto t0 = clock(); vi col = bipEdgeColoring(L, R, ed);
	double t = secs(t0);
	int D = col.empty() ? 0 : *max_element(all(col)) + 1;
	cout << name << " L=" << L << " R=" << R << " m=" << sz(ed) << " D="
		<< D << " time " << t << "s" << endl;
	check(L, R, ed, col);
}

int main(int argc, char** argv) {
	srand(99);
	int iters = argc > 1 ? atoi(argv[1]) : 50000;
	rep(it,0,iters) {
		int L = randIncl(0, 8), R = randIncl(0, 8);
		int m = randIncl(0, 30);
		vector<pii> ed;
		int mode = rand() % 4;
		if (mode == 0) { // simple
			set<pii> s;
			for (auto e : randMulti(L, R, m)) if (s.insert(e).second)
				ed.push_back(e);
		} else if (mode == 1) { // complete bipartite, maybe doubled
			int k = randIncl(1, 3);
			rep(t,0,k) rep(a,0,L) rep(b,0,R) ed.push_back({a, b});
			shuffle(all(ed), mt19937(it));
		} else if (mode == 2) { // few nodes, many parallel edges
			ed = randMulti(min(L, 2), min(R, 3), m);
		} else ed = randMulti(L, R, m);
		check(L, R, ed, bipEdgeColoring(L, R, ed));
	}
	// D-regular multigraph (union of D random perfect matchings)
	// -> every color class is a perfect matching
	rep(it,0,500) {
		int n = randIncl(1, 30), D = randIncl(1, 8); vector<pii> ed;
		rep(t,0,D) {
			vi p(n); iota(all(p), 0); shuffle(all(p), mt19937(it * 10 + t));
			rep(i,0,n) ed.push_back({i, p[i]});
		}
		vi col = bipEdgeColoring(n, n, ed);
		check(n, n, ed, col);
		vi cnt(D);
		for (int c : col) cnt[c]++;
		rep(c,0,D) assert(cnt[c] == n);
	}
	cout << "random checks ok" << endl;
	if (argc > 1) { cout << "Tests passed!" << endl; return 0; }
	timeIt("random", 2000, 2000, randMulti(2000, 2000, 200000));
	timeIt("random (CF600F size)", 1000, 1000, randMulti(1000, 1000, 100000));
	{
		int n = 2000, D = 100; vector<pii> ed;
		rep(t,0,D) {
			vi p(n); iota(all(p), 0); shuffle(all(p), mt19937(t));
			rep(i,0,n) ed.push_back({i, p[i]});
		}
		timeIt("100-regular", n, n, ed);
	}
	{
		auto ed = randMulti(2000, 2000, 200000); sort(all(ed));
		timeIt("random, sorted input", 2000, 2000, ed);
		vector<pii> gr; // path-like: i -- i, i -- i+1 (long paths)
		rep(t,0,50) rep(i,0,4000) gr.push_back({i, (i + t) % 4000});
		timeIt("circulant", 4000, 4000, gr);
	}
	timeIt("dense multi", 50, 50, randMulti(50, 50, 200000));
	timeIt("skewed", 20, 4000, randMulti(20, 4000, 200000));
	cout << "Tests passed!" << endl;
	return 0;
}
