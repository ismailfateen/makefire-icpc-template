#include "../utilities/template.h"
#include "../../content/various/SimulatedAnnealing.h"

typedef vector<vector<double>> M;
double cost(M& d, vi& p) {
	double r = 0;
	rep(i,0,sz(p)) r += d[p[i]][p[(i + 1) % sz(p)]];
	return r;
}
M gen(int n, double S, mt19937& rng) {
	vector<pair<double, double>> q(n);
	for (auto& [x, y] : q) x = double(rng() % 100000) * S / 1e5,
		y = double(rng() % 100000) * S / 1e5;
	M d(n, vector<double>(n));
	rep(i,0,n) rep(j,0,n) d[i][j] = hypot(q[i].first - q[j].first,
		q[i].second - q[j].second);
	return d;
}
bool isPerm(vi p, int n) {
	sort(all(p)); vi id(n); iota(all(id), 0); return p == id;
}
// independent reference: nearest neighbour + 2-opt to local optimum
double twoOpt(M& d) {
	int n = sz(d); vi p{0}, used(n); used[0] = 1;
	rep(k,1,n) {
		int b = -1;
		rep(j,0,n) if (!used[j] && (b < 0 || d[p.back()][j] <
			d[p.back()][b])) b = j;
		p.push_back(b), used[b] = 1;
	}
	for (bool imp = 1; imp;) {
		imp = 0;
		rep(i,0,n - 1) rep(j,i + 2,n) {
			int a = p[i], b = p[i+1], c = p[j], e = p[(j+1) % n];
			if (d[a][c] + d[b][e] < d[a][b] + d[c][e] - 1e-9)
				reverse(p.begin() + i + 1, p.begin() + j + 1), imp = 1;
		}
	}
	return cost(d, p);
}

int main() {
	mt19937 rng(11);
	// degenerate sizes
	rep(n,0,4) { M d = gen(n, 100, rng); vi p = anneal(d, 0.01, 10, .01);
		assert(isPerm(p, n)); }
	int hit = 0, tot = 0; double worst = 1;
	rep(it,0,600) {
		int n = 5 + it % 5;
		M d = gen(n, 100, rng);
		if (it % 7 == 0) rep(i,0,n) rep(j,0,i) // non-metric costs
			d[i][j] = d[j][i] = double(rng() % 100);
		vi p(n); iota(all(p), 0);
		double opt = 1e18;
		do opt = min(opt, cost(d, p)); while (next_permutation(p.begin()
			+ 1, p.end()));
		vi r = anneal(d, 0.03, 10, 0.01);
		assert(isPerm(r, n));
		double c = cost(d, r);
		assert(c >= opt - 1e-6);
		hit += c <= opt + 1e-6, tot++, worst = max(worst, c / opt);
	}
	cout << "small: optimum hit " << hit << "/" << tot << ", worst ratio "
		<< worst << endl;
	int n = 1000;
	M d = gen(n, 1e4, rng);
	double ref = twoOpt(d);
	auto t = clock();
	vi r = anneal(d, 2.0, 100, 1);
	double tm = (double)(clock() - t) / CLOCKS_PER_SEC;
	assert(isPerm(r, n));
	double c = cost(d, r), bhh = 0.7124 * sqrt(n * 1e8);
	cout << "n=1000: SA " << c << " in " << tm << "s, NN+2opt " << ref
		<< ", SA/2opt " << c / ref << ", SA/BHH-estimate " << c / bhh
		<< endl;
	assert(c < ref);
	cout << "Tests passed!" << endl;
}
