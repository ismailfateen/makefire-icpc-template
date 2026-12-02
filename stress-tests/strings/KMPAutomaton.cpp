#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/strings/KMPAutomaton.h"

int main() {
	int cases = 0;
	rep(it,0,20000) {
		int n = rnd(1, 10), m = rnd(0, 40), k = rnd(1, 3);
		string s(n, 'a'), t(m, 'a');
		for (auto& c : s) c = char('a' + rnd(0, k - 1));
		for (auto& c : t) c = char('a' + rnd(0, k));
		auto a = kmpAutomaton(s);
		int st = 0;
		rep(i,0,m) {
			st = a[st][t[i] - 'a'];
			string T = t.substr(0, i + 1);
			int b = 0;
			rep(l,1,min(n, i + 1) + 1) if (T.substr(i + 1 - l) == s.substr(0, l)) b = l;
			assert(st == b);
		}
		cases++;
	}
	// max size: |s| = 1e6, |t| = 1e7, vs KMP.h match
	string s(1000000, 'a'), t(10000000, 'a');
	for (auto& c : s) c = char('a' + rnd(0, 25));
	rep(i,0,sz(t)) t[i] = rnd(0, 9999) ? s[i % 1000] : char('a' + rnd(0, 1));
	s = s.substr(0, 1000) + s.substr(0, 1000);
	auto t0 = clock();
	auto a = kmpAutomaton(s);
	int st = 0; vi got;
	rep(i,0,sz(t)) if ((st = a[st][t[i] - 'a']) == sz(s)) got.push_back(i - sz(s) + 1);
	double tt = double(clock() - t0) / CLOCKS_PER_SEC;
	assert(got == match(t, s));
	string big(1000000, 'a');
	for (auto& c : big) c = char('a' + rnd(0, 25));
	t0 = clock(); auto A = kmpAutomaton(big);
	printf("cases %d; t=1e7 %.2fs, %d matches; n=1e6 build %.2fs\n", cases, tt, sz(got), double(clock() - t0) / CLOCKS_PER_SEC);
	cout << "OK" << endl;
}
