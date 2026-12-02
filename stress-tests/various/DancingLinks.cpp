#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/DancingLinks.h"
int main() {
	rep(it,0,5000) {
		int n = (int)rnd(0, 8), p = (int)(rnd(0, 2) ? n : rnd(0, n)), r = (int)rnd(0, 10);
		vector<vi> rows(r);
		DLX d(n, p);
		rep(i,0,r) {
			rep(c,0,n) if (rnd(0, 3) == 0) rows[i].push_back(c);
			shuffle(all(rows[i]), rng);
			d.addRow(i * 10 + 3, rows[i]);
		}
		bool exists = false;
		rep(m,0,1 << r) {
			vi cnt(n);
			rep(i,0,r) if (m >> i & 1) for (int c : rows[i]) cnt[c]++;
			bool ok = true;
			rep(c,0,n) if (cnt[c] > 1 || (c < p && cnt[c] != 1)) ok = false;
			if (ok) { exists = true; break; }
		}
		bool got = d.solve();
		assert(got == exists);
		if (got) {
			vi cnt(n), seen(r);
			for (int id : d.ans) {
				assert(id % 10 == 3 && !seen[id / 10]);
				seen[id / 10] = 1;
				for (int c : rows[id / 10]) cnt[c]++;
			}
			rep(c,0,n) assert(cnt[c] <= 1 && (c >= p || cnt[c] == 1));
		}
	}
	// counting via modified solve: n-queens-free sanity, 9x9 sudoku
	string g = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";
	DLX d(324);
	rep(i,0,9) rep(j,0,9) rep(v,0,9) if (g[i*9+j] == '0' || g[i*9+j] - '1' == v)
		d.addRow(i * 81 + j * 9 + v, {i*9+j, 81 + i*9+v, 162 + j*9+v, 243 + (i/3*3+j/3)*9+v});
	auto t0 = clock();
	assert(d.solve());
	string s(81, '?');
	for (int id : d.ans) s[id / 9] = char('1' + id % 9);
	assert(s == "534678912672195348198342567859761423426853791713924856961537284287419635345286179");
	cerr << "sudoku: " << double(clock() - t0) / CLOCKS_PER_SEC << "s\n";
	cout << "OK" << endl;
}
