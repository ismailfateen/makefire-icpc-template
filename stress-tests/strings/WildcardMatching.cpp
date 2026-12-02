#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/strings/WildcardMatching.h"

int main() {
	int cases = 0;
	assert(wildcardMatch("abcab", "?b") == vi({0, 3}));
	rep(it,0,20000) {
		int n = rnd(0, it < 10000 ? 10 : 80), m = rnd(1, it < 10000 ? 10 : 20), k = rnd(1, 4);
		char w = it % 3 ? '?' : '*';
		auto gen = [&](int len, int wp) {
			string s(len, 'a');
			for (auto& c : s) c = rnd(0, 99) < wp ? w : char((it % 4 ? 'a' : '!') + rnd(0, k - 1) * (it % 5 ? 1 : 40));
			return s;
		};
		string t = gen(n, it % 2 ? 0 : 20), p = gen(m, rnd(0, 50));
		vi res = wildcardMatch(t, p, w), b;
		rep(i,0,n-m+1) {
			bool ok = 1;
			rep(j,0,m) if (t[i+j] != w && p[j] != w && t[i+j] != p[j]) ok = 0;
			if (ok) b.push_back(i);
		}
		assert(res == b);
		cases++;
	}
	int n = 1000000, m = 300000;
	string t(n, 'a'), p(m, 'a');
	for (auto& c : t) c = rnd(0, 9) ? char('a' + rnd(0, 25)) : '?';
	rep(i,0,m) p[i] = rnd(0, 1) ? t[1234 + i] : '?';
	auto t0 = clock();
	vi r = wildcardMatch(t, p);
	double tt = double(clock() - t0) / CLOCKS_PER_SEC;
	vi b;
	rep(i,0,n-m+1) {
		bool ok = 1;
		for (int j = 0; j < m && ok; j++) if (t[i+j] != '?' && p[j] != '?' && t[i+j] != p[j]) ok = 0;
		if (ok) b.push_back(i);
	}
	assert(r == b);
	printf("cases %d; n=1e6 m=3e5 %.2fs, %d matches\n", cases, tt, sz(r));
	cout << "OK" << endl;
}
