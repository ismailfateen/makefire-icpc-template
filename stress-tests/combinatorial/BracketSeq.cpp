#include "../utilities/template.h"

#include "../../content/combinatorial/BracketSeq.h"

mt19937_64 rng(7);
const ll P1 = 1000000007, P2 = 998244353;

int main() {
	// usage line
	assert(bracketUnrank(6, 1) == "(()())");
	{ string s = "(()())"; assert(bracketRank(s) == 1);
	  assert(nextBracket(s) && s == "(())()"); }
	// exhaustive: all strings in lex order ('(' < ')' <=> bit 0 < 1)
	for (int n = 0; n <= 20; n += 2) {
		vector<string> v;
		rep(m,0,1<<n) {
			string s; int b = 0; bool ok = 1;
			for (int i = n - 1; i >= 0; i--) {
				char c = m >> i & 1 ? ')' : '(';
				s += c, b += c == '(' ? 1 : -1, ok &= b >= 0;
			}
			if (ok && !b) v.push_back(s);
		}
		assert(is_sorted(all(v)));
		assert(bways(n, 0) == sz(v));
		rep(k,0,sz(v)) {
			assert(bracketUnrank(n, k) == v[k]);
			assert(bracketRank(v[k]) == k);
			assert(bracketRank(v[k], P1) == k);
			assert(bracketRank(v[k], 23) == k % 23);
			string s = v[k];
			bool r = nextBracket(s);
			assert(r == (k + 1 < sz(v)));
			if (r) assert(s == v[k+1]);
			else assert(s == v[k]);
		}
		// prefix counts: # with prefix = bways(n - len, bal)
		if (n <= 14) {
			map<string, ll> pre;
			for (auto& s : v) rep(l,0,n+1) pre[s.substr(0, l)]++;
			for (auto& [p, c] : pre) {
				int b = 0;
				for (char ch : p) b += ch == '(' ? 1 : -1;
				assert(bways(n - sz(p), b) == c);
			}
			// prefixes that never appear give 0 (if valid so far)
			rep(l,0,n+1) rep(m,0,1<<l) {
				string p; int b = 0; bool ok = 1;
				rep(i,0,l) p += m >> i & 1 ? ')' : '(',
					b += m >> i & 1 ? -1 : 1, ok &= b >= 0;
				if (ok) assert(bways(n - l, b) == pre[p]);
			}
		}
	}
	puts("exhaustive ok");
	// bways vs capped DP
	{
		int R = 300;
		vector<vector<ll>> d(R + 1, vector<ll>(R + 2));
		d[0][0] = 1;
		rep(r,1,R+1) rep(b,0,r+1) {
			ll x = d[r-1][b+1] + (b ? d[r-1][b-1] : 0);
			d[r][b] = min(x, BLIM);
		}
		rep(r,0,R+1) rep(b,-2,R+3) {
			ll e = b < 0 || b > r ? 0 : d[r][b];
			assert(bways(r, b) == e);
		}
	}
	puts("bways ok");
	// exact rank up to n = 70, random
	ll cat70 = bways(70, 0);
	assert(cat70 == 3116285494907301262LL);
	rep(it,0,20000) {
		int n = 2 * int(rng() % 36);
		ll tot = bways(n, 0), k = (ll)(rng() % tot);
		if (it % 7 == 0) k = tot - 1;
		if (it % 7 == 1) k = 0;
		string s = bracketUnrank(n, k);
		assert(bracketRank(s) == k);
		assert(bracketRank(s, P1) == k % P1);
		assert(bracketRank(s, P2) == k % P2);
		string t = s;
		if (nextBracket(t)) assert(k + 1 < tot &&
			t == bracketUnrank(n, k + 1) && t > s);
		else assert(k == tot - 1);
	}
	puts("random small ok");
	// big n: capped unrank vs mod rank, next
	rep(it,0,30) {
		int n = 2 * int(rng() % 300 + 36);
		ll k = (ll)(rng() % (ll)1e18);
		string s = bracketUnrank(n, k);
		int b = 0;
		for (char c : s) b += c == '(' ? 1 : -1, assert(b >= 0);
		assert(!b && sz(s) == n);
		assert(bracketRank(s, P1) == k % P1);
		assert(bracketRank(s, P2) == k % P2);
		string t = s; assert(nextBracket(t));
		assert(t == bracketUnrank(n, k + 1));
		assert(bracketRank(t, P1) == (k + 1) % P1);
	}
	// last sequence "()()...()"
	{
		string s; rep(i,0,100) s += "()";
		assert(!nextBracket(s));
	}
	int n = 200000;
	ll k = (ll)(rng() % (ll)1e18);
	auto t0 = clock();
	string s = bracketUnrank(n, k);
	printf("unrank n=2e5: %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
	t0 = clock();
	ll r = bracketRank(s, P1);
	printf("rank mod p n=2e5: %.3fs\n",
		double(clock() - t0) / CLOCKS_PER_SEC);
	assert(r == k % P1);
	string u = s; nextBracket(u);
	assert(u == bracketUnrank(n, k + 1));
	// random big sequence: rank mod p of it and next consistent
	{
		string w; int b = 0;
		rep(i,0,n) {
			int rem = n - i;
			bool open = b == 0 || (b < rem - 1 && rng() % 2);
			w += open ? '(' : ')', b += open ? 1 : -1;
		}
		assert(!b);
		t0 = clock();
		ll r1 = bracketRank(w, P2);
		string w2 = w;
		if (nextBracket(w2)) assert(bracketRank(w2, P2) == (r1 + 1) % P2);
		printf("rank+next random n=2e5: %.3fs\n",
			double(clock() - t0) / CLOCKS_PER_SEC);
	}
	puts("Tests passed!");
}
