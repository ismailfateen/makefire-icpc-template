#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/strings/Lyndon.h"

bool lyndon(const string& w) {
	rep(i,1,sz(w)) if (!(w < w.substr(i))) return false;
	return !w.empty();
}

int main() {
	int cases = 0;
	assert(duval("abacab") == vi({0, 4}));
	rep(it,0,50000) {
		int n = rnd(0, it < 25000 ? 8 : 30), k = rnd(1, 3);
		string s(n, 'a');
		for (auto& c : s) c = char('a' + rnd(0, k - 1));
		vi f = duval(s), b;
		for (int i = 0; i < n;) {
			int l = n - i;
			while (!lyndon(s.substr(i, l))) l--;
			b.push_back(i); i += l;
		}
		assert(f == b);
		rep(t,0,sz(f)) {
			int e = t + 1 < sz(f) ? f[t+1] : n;
			assert(lyndon(s.substr(f[t], e - f[t])));
			if (t) assert(s.substr(f[t-1], f[t] - f[t-1]) >= s.substr(f[t], e - f[t]));
		}
		if (n) {
			int m = 0;
			rep(i,1,n) if (s.substr(i) < s.substr(m)) m = i;
			assert(f.back() == m);
		}
		cases++;
	}
	string big(10000000, 'a');
	for (auto& c : big) c = char('a' + rnd(0, 1));
	auto t0 = clock();
	vi f = duval(big);
	printf("cases %d; n=1e7 %d factors %.2fs\n", cases, sz(f), double(clock() - t0) / CLOCKS_PER_SEC);
	cout << "OK" << endl;
}
