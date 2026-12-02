#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/strings/Runs.h"

vector<array<int, 3>> brute(const string& s) {
	int n = sz(s);
	vector<array<int, 3>> r;
	rep(l,0,n) rep(e,l+1,n+1) {
		int p = 1;
		for (;; p++) {
			bool ok = 1;
			rep(k,l,e-p) if (s[k] != s[k+p]) { ok = 0; break; }
			if (ok) break;
		}
		if (e - l < 2 * p) continue;
		if (l > 0 && s[l-1] == s[l-1+p]) continue;
		if (e < n && s[e] == s[e-p]) continue;
		r.push_back({l, e, p});
	}
	sort(all(r));
	return r;
}

int main() {
	int cases = 0;
	rep(it,0,30000) {
		int n = rnd(0, it < 15000 ? 10 : 40), k = rnd(1, it % 2 ? 2 : 4);
		string s(n, 'a');
		for (auto& c : s) c = char('a' + rnd(0, k - 1));
		if (it % 7 == 0 && n) { // fibonacci-like / periodic
			int p = rnd(1, 5);
			rep(i,p,n) if (rnd(0, 9)) s[i] = s[i-p];
		}
		auto a = runs(s), b = brute(s);
		assert(a == b);
		assert(sz(a) < max(n, 1));
		cases++;
	}
	string f = "a", g = "ab";
	while (sz(g) < 1000000) { string h = g + f; f = g; g = h; }
	auto t0 = clock();
	auto r = runs(g);
	double t = double(clock() - t0) / CLOCKS_PER_SEC;
	string big(1000000, 'a');
	for (auto& c : big) c = char('a' + rnd(0, 1));
	t0 = clock();
	auto r2 = runs(big);
	double t2 = double(clock() - t0) / CLOCKS_PER_SEC;
	printf("cases %d; fib n=%d runs=%d %.2fs; random 1e6 runs=%d %.2fs\n", cases, sz(g), sz(r), t, sz(r2), t2);
	cout << "OK" << endl;
}
