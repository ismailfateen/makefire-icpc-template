#include "../utilities/template.h"
#include "../../content/strings/BitsetMatch.h"

int naive(const string& s, int l, int r, const string& t) {
	int c = 0, m = sz(t);
	rep(i,l,r - m + 2) c += s.compare(i, m, t) == 0;
	return c;
}

int main() {
	mt19937 rng(7);
	auto rnd = [&](int k) { return int(rng() % k); };
	rep(it,0,3000) {
		int n = rnd(40) + 1, a = rnd(3) + 1;
		string s;
		rep(i,0,n) s += char('a' + rnd(a));
		static BitsetMatch* bm; delete bm; bm = new BitsetMatch(s);
		rep(q,0,200) {
			if (rnd(3) == 0) {
				int i = rnd(n); char c = char('a' + rnd(a));
				bm->set(i, c), s[i] = c;
			} else {
				int l = rnd(n), r = rnd(n);
				if (l > r) swap(l, r);
				string t;
				int m = rnd(4) ? rnd(4) + 1 : rnd(n + 2) + 1;
				rep(i,0,m) t += char('a' + rnd(a));
				if (rnd(4) == 0) t = s.substr(l, rnd(r - l + 1) + 1);
				assert(bm->count(l, r, t) == naive(s, l, r, t));
			}
		}
	}
	// a string at the size limit, pattern at the end
	{
		string s(BMN - 1, 'a');
		static BitsetMatch bm(s);
		assert(bm.count(0, BMN - 2, "a") == BMN - 1);
		assert(bm.count(0, BMN - 2, s) == 1);
		assert(bm.count(5, BMN - 2, "aaa") == BMN - 1 - 5 - 2);
		bm.set(BMN - 2, 'b');
		assert(bm.count(0, BMN - 2, "ab") == 1);
		assert(bm.count(0, BMN - 3, "ab") == 0);
	}
	// timing: CF 914F worst-ish, n = q = 1e5, total |t| = 1e5
	string s;
	rep(i,0,BMN - 1) s += char('a' + rnd(2));
	static BitsetMatch bm(s);
	auto t0 = clock();
	ll sum = 0; int left = 100000;
	rep(q,0,100000) {
		if (q % 2) { bm.set(rnd(BMN - 1), char('a' + rnd(2))); continue; }
		int m = max(1, min(left, 2)); left -= m;
		string t;
		rep(i,0,m) t += char('a' + rnd(2));
		sum += bm.count(0, BMN - 2, t);
	}
	cout << "1e5 ops: " << (double)(clock()-t0)/CLOCKS_PER_SEC << "s "
		<< sum << endl;
	cout << "Tests passed!" << endl;
}
