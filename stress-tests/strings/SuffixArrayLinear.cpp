#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/strings/SuffixArrayLinear.h"
#include "../../content/strings/SuffixArray.h"

int main() {
	int cases = 0;
	rep(it,0,20000) {
		int n = rnd(0, it < 10000 ? 12 : 200), k = rnd(1, it % 3 == 0 ? 2 : 26);
		string s(n, 'a');
		for (auto& c : s) c = char(rnd(1, k) + (it % 5 == 0 ? 200 : 'a' - 1));
		SuffixArrayLin A(s);
		vi sa(n + 1); iota(all(sa), 0);
		sort(all(sa), [&](int a, int b) { return s.substr(a) < s.substr(b); });
		assert(A.sa == sa);
		assert(sz(A.lcp) == n + 1 && A.lcp[0] == 0);
		rep(i,1,n+1) {
			int a = sa[i], b = sa[i-1], l = 0;
			while (a + l < n && b + l < n && s[a+l] == s[b+l]) l++;
			assert(A.lcp[i] == l);
		}
		if (n && (unsigned char)s[0] < 128) {
			SuffixArray B(s);
			assert(B.sa == A.sa && B.lcp == A.lcp);
		}
		cases++;
	}
	// integer alphabet, repetitive
	rep(it,0,2000) {
		int n = rnd(1, 50), K = rnd(3, 6);
		vi v(n); for (int& x : v) x = rnd(1, K - 1);
		if (it % 2) rep(i,0,n) v[i] = 1 + (i % 3 == 0);
		v.push_back(0);
		vi sa = sais(v, K), b(n + 1); iota(all(b), 0);
		sort(all(b), [&](int x, int y) { return lexicographical_compare(v.begin() + x, v.end(), v.begin() + y, v.end()); });
		assert(sa == b);
		cases++;
	}
	string big(2000000, 'a');
	for (auto& c : big) c = char('a' + rnd(0, 1));
	auto t0 = clock();
	SuffixArrayLin L(big);
	double t1 = double(clock() - t0) / CLOCKS_PER_SEC;
	t0 = clock();
	SuffixArray S(big);
	double t2 = double(clock() - t0) / CLOCKS_PER_SEC;
	assert(L.sa == S.sa && L.lcp == S.lcp);
	string ab(2000000, 'a');
	t0 = clock();
	SuffixArrayLin L2(ab);
	double t3 = double(clock() - t0) / CLOCKS_PER_SEC;
	rep(i,0,sz(ab)+1) assert(L2.sa[i] == sz(ab) - i);
	t0 = clock(); SuffixArray S2(ab);
	double t4 = double(clock() - t0) / CLOCKS_PER_SEC;
	assert(S2.sa == L2.sa && S2.lcp == L2.lcp);
	printf("cases %d, n=2e6: SA-IS %.2fs, doubling %.2fs, aaaa: SA-IS %.2fs doubling %.2fs\n", cases, t1, t2, t3, t4);
	cout << "OK" << endl;
}
