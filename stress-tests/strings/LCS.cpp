#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/strings/LCS.h"

int dp(const string& a, const string& b) {
	vector<vi> d(sz(a) + 1, vi(sz(b) + 1));
	rep(i,0,sz(a)) rep(j,0,sz(b))
		d[i+1][j+1] = a[i] == b[j] ? d[i][j] + 1 : max(d[i][j+1], d[i+1][j]);
	return d[sz(a)][sz(b)];
}
bool isSub(const string& w, const string& s) {
	int j = 0;
	for (char c : s) if (j < sz(w) && w[j] == c) j++;
	return j == sz(w);
}

int main() {
	int cases = 0;
	rep(it,0,20000) {
		int n = rnd(0, it < 10000 ? 10 : 300), m = rnd(0, it < 10000 ? 10 : 300), k = rnd(1, 5);
		string a(n, 'a'), b(m, 'a');
		for (auto& c : a) c = char((it % 3 ? 'a' : 200) + rnd(0, k - 1));
		for (auto& c : b) c = char((it % 3 ? 'a' : 200) + rnd(0, k - 1));
		int L = dp(a, b);
		assert(lcsLen(a, b) == L);
		string w = lcsStr(a, b);
		assert(sz(w) == L && isSub(w, a) && isSub(w, b));
		cases++;
	}
	int n = 100000;
	string a(n, 'a'), b(n, 'a');
	for (auto& c : a) c = char('a' + rnd(0, 25));
	for (auto& c : b) c = char('a' + rnd(0, 25));
	auto t0 = clock();
	int L = lcsLen(a, b);
	double t1 = double(clock() - t0) / CLOCKS_PER_SEC;
	string a2 = a.substr(0, 10000), b2 = b.substr(0, 10000);
	t0 = clock();
	string w = lcsStr(a2, b2);
	double t2 = double(clock() - t0) / CLOCKS_PER_SEC;
	assert(sz(w) == lcsLen(a2, b2) && isSub(w, a2) && isSub(w, b2));
	printf("cases %d; lcsLen 1e5x1e5=%d %.2fs; lcsStr 1e4x1e4 %.2fs\n", cases, L, t1, t2);
	cout << "OK" << endl;
}
