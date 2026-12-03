#include "../utilities/template.h"
#include "../../content/strings/SubstringOrder.h"

void check(const string& s) {
	int n = sz(s);
	vector<string> al;
	rep(i,0,n) rep(j,i+1,n+1) al.push_back(s.substr(i, j - i));
	sort(all(al));
	vector<string> dis = al;
	dis.erase(unique(all(dis)), dis.end());
	SubstringOrder so(s);
	assert(so.D[1][0] == sz(al) && so.D[0][0] == sz(dis));
	rep(k,0,sz(al)) assert(so.kth(k + 1, 1) == al[k]);
	rep(k,0,sz(dis)) assert(so.kth(k + 1, 0) == dis[k]);
	assert(so.kth(sz(al) + 1, 1) == "" && so.kth(sz(dis) + 1, 0) == "");
	assert(so.kth((ll)1e18, 0) == "");
	assert(sz(so.byLen) == n + 1 && so.byLen[0] == 0);
	vector<ll> bl(n + 1);
	for (auto& t : dis) bl[sz(t)]++;
	assert(bl == so.byLen);
}

int main() {
	mt19937 rng(5);
	check("a"); check("aaaaaaaaaaaa"); check("ab"); check("ba");
	check("abababababab"); check("zyxwvutsrqpo");
	rep(it,0,20000) {
		int n = int(rng() % 12) + 1, a = int(rng() % 3) + 1;
		string s;
		rep(i,0,n) s += char('a' + rng() % a);
		check(s);
	}
	// large: CSES-like, n = 1e5
	string s;
	rep(i,0,100000) s += char('a' + rng() % 26);
	auto t = clock();
	SubstringOrder so(s);
	string r1 = so.kth(so.D[0][0], 0), r2 = so.kth(so.D[1][0], 1);
	// largest substring = largest suffix
	string best;
	rep(i,0,sz(s)) if (s.compare(i, string::npos, best) > 0)
		best = s.substr(i);
	assert(r1 == best && r2 == best);
	ll tot = 0; for (ll x : so.byLen) tot += x;
	assert(tot == so.D[0][0]);
	string aa(100000, 'a');
	SubstringOrder sa2(aa);
	assert(sa2.kth(5000050000LL, 1) == aa);
	assert(sa2.kth(100000, 1) == "a" && sa2.kth(100001, 1) == "aa");
	assert(sa2.kth(77777, 0) == string(77777, 'a'));
	cout << "n=1e5 build+queries: " << (double)(clock()-t)/CLOCKS_PER_SEC
		<< "s" << endl;
	cout << "Tests passed!" << endl;
}
