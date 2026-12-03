#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/CDQ.h"

int main() {
	rep(it,0,30000) {
		int n = (int)rnd(0, it < 100 ? 2 : 60);
		int V = (int)rnd(0, 4) ? (int)rnd(0, 3) : (int)rnd(0, 1000);
		vector<array<int,3>> p(n);
		for (auto& x : p) for (int& y : x) y = (int)rnd(-V, V);
		if (n && rnd(0, 4) == 0) // many exact duplicates
			for (auto& x : p) x = p[rnd(0, n - 1)];
		if (n && rnd(0, 9) == 0) for (auto& x : p) x = p[0];
		vi r = dominance(p);
		rep(i,0,n) {
			int c = 0;
			rep(j,0,n) if (j != i && p[j][0] <= p[i][0] &&
				p[j][1] <= p[i][1] && p[j][2] <= p[i][2]) c++;
			assert(r[i] == c);
		}
	}
	// known: all identical -> n-1 each; chain -> i
	{
		vector<array<int,3>> p(5, {1, 1, 1});
		for (int x : dominance(p)) assert(x == 4);
		vector<array<int,3>> q;
		rep(i,0,5) q.push_back({5 - i, 5 - i, 5 - i});
		vi r = dominance(q);
		rep(i,0,5) assert(r[i] == 4 - i);
	}
	int n = 200000; vector<array<int,3>> p(n);
	for (auto& x : p) for (int& y : x) y = (int)rnd(-1e9, 1e9);
	auto t = clock();
	vi r = dominance(p);
	cerr << "n=2e5: " << double(clock() - t) / CLOCKS_PER_SEC << "s" << endl;
	for (auto& x : p) for (int& y : x) y = (int)rnd(1, 50);
	t = clock();
	r = dominance(p);
	cerr << "n=2e5 dups: " << double(clock() - t) / CLOCKS_PER_SEC << "s" << endl;
	cout << r[0] % 2 << " OK" << endl;
}
