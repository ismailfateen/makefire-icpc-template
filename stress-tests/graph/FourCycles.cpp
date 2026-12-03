#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/FourCycles.h"

vector<pii> randSimple(int n, int m) { // m attempts, deduped
	set<pii> seen; vector<pii> ed;
	rep(i,0,m) {
		int a = randRange(n), b = randRange(n);
		if (a == b || !seen.insert(minmax(a, b)).second) continue;
		ed.push_back({a, b});
	}
	return ed;
}

ll brute(int n, const vector<pii>& ed) {
	vector<vector<bool>> A(n, vector<bool>(n));
	for (auto [a, b] : ed) A[a][b] = A[b][a] = 1;
	ll r = 0; // a = min vertex, opposite c, middles b < d
	rep(a,0,n) rep(c,a+1,n) rep(b,a+1,n) rep(d,b+1,n)
		if (b != c && d != c && A[a][b] && A[b][c] && A[c][d] && A[d][a])
			r++;
	return r;
}

ll C(ll n, ll k) {
	ll r = 1;
	rep(i,0,(int)k) r = r * (n - i) / (i + 1);
	return r;
}

double secs(clock_t t0) { return (double)(clock() - t0) / CLOCKS_PER_SEC; }

void timeIt(const char* name, int n, const vector<pii>& ed, ll expect) {
	auto t0 = clock(); ll r = fourCycles(n, ed);
	cout << name << " m=" << sz(ed) << " c4=" << r << " time " << secs(t0)
		<< "s" << endl;
	if (expect >= 0) assert(r == expect);
}

int main(int argc, char** argv) {
	srand(31337);
	int iters = argc > 1 ? atoi(argv[1]) : 30000;
	rep(it,0,iters) {
		int n = randIncl(0, 12);
		int m = randIncl(0, n * n);
		auto ed = randSimple(max(n, 1), n ? m : 0);
		if (!n) ed.clear();
		assert(fourCycles(n, ed) == brute(n, ed));
	}
	rep(n,0,40) { // complete graphs
		vector<pii> ed;
		rep(i,0,n) rep(j,0,i) ed.push_back({i, j});
		assert(fourCycles(n, ed) == 3 * C(n, 4));
	}
	rep(a,0,15) rep(b,0,15) { // complete bipartite
		vector<pii> ed;
		rep(i,0,a) rep(j,0,b) ed.push_back({i, a + j});
		assert(fourCycles(a + b, ed) == C(a, 2) * C(b, 2));
	}
	cout << "brute ok" << endl;
	if (argc > 1) { cout << "Tests passed!" << endl; return 0; }
	int n = 200000;
	timeIt("random n=2e5", n, randSimple(n, 200000), -1);
	timeIt("random n=2000", 2000, randSimple(2000, 200000), -1);
	{
		vector<pii> ed; int h = 400; // hub clique + leaves
		rep(i,0,h) rep(j,0,i) ed.push_back({i, j});
		for (int i = h; sz(ed) < 200000; i++) ed.push_back({i % h, i});
		timeIt("hub-clique+leaves", n, ed, -1);
	}
	{ // K_{2, 99999}: C(99999, 2) cycles
		vector<pii> ed;
		rep(i,2,100001) ed.push_back({0, i}), ed.push_back({1, i});
		timeIt("K_2,99999", 100001, ed, C(99999, 2));
	}
	{ // K_{447,447}
		vector<pii> ed; int k = 447;
		rep(i,0,k) rep(j,0,k) ed.push_back({i, k + j});
		timeIt("K_447,447", 2 * k, ed, C(k, 2) * C(k, 2));
	}
	{
		int k = 632; vector<pii> ed;
		rep(i,0,k) rep(j,0,i) ed.push_back({j, i});
		timeIt("K_632", k, ed, 3 * C(k, 4));
	}
	{ // star: 0 cycles
		vector<pii> ed;
		rep(i,1,n) ed.push_back({0, i});
		timeIt("star", n, ed, 0);
	}
	cout << "Tests passed!" << endl;
	return 0;
}
