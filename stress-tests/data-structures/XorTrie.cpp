#include "../utilities/template.h"
#include "../../content/data-structures/XorTrie.h"
mt19937 rng(26);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int main() {
	rep(it, 0, 5000) {
		XorTrie t; multiset<int> s; int hv = it % 3 ? 7 : (1 << 30) - 1;
		rep(q, 0, 60) {
			int x = rnd(0, hv);
			if (s.empty() || rnd(0, 2)) { t.ins(x); s.insert(x); }
			else if (rnd(0, 1)) { auto i = s.begin(); advance(i, rnd(0, sz(s) - 1)); t.ins(*i, -1); s.erase(i); }
			if (!s.empty()) { int mx = 0, mn = INT_MAX; for (int y : s) mx = max(mx, x ^ y), mn = min(mn, x ^ y); assert(t.maxXor(x) == mx && t.minXor(x) == mn); }
		}
	}
	{
		auto t0 = chrono::steady_clock::now(); XorTrie t; ll chk = 0;
		rep(q, 0, 1000000) { int x = rnd(0, (1 << 30) - 1); t.ins(x); chk += t.maxXor(x ^ 12345) + t.minXor(x + 1); }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
