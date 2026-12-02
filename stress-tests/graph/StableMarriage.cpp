#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/StableMarriage.h"

int main() {
	rep(it,0,5000) {
		int n = (int)rnd(0, 6);
		vector<vi> a(n), b(n), ra(n, vi(n)), rb(n, vi(n));
		rep(i,0,n) {
			a[i] = b[i] = vi(n);
			iota(all(a[i]), 0), iota(all(b[i]), 0);
			shuffle(all(a[i]), rng), shuffle(all(b[i]), rng);
			rep(k,0,n) ra[i][a[i][k]] = k, rb[i][b[i][k]] = k;
		}
		auto stable = [&](vi& m) {
			vi w(n);
			rep(i,0,n) w[m[i]] = i;
			rep(i,0,n) rep(j,0,n) if (ra[i][j] < ra[i][m[i]] && rb[j][i] < rb[j][w[j]])
				return false;
			return true;
		};
		vi m = stableMarriage(a, b);
		vi chk = m; sort(all(chk));
		rep(i,0,n) assert(chk[i] == i);
		assert(stable(m));
		vi p(n); iota(all(p), 0);
		do {
			if (stable(p)) rep(i,0,n) assert(ra[i][m[i]] <= ra[i][p[i]]);
		} while (next_permutation(all(p)));
	}
	{
		int n = 2000;
		vector<vi> a(n, vi(n)), b(n, vi(n));
		rep(i,0,n) iota(all(a[i]), 0), iota(all(b[i]), 0), shuffle(all(a[i]), rng), shuffle(all(b[i]), rng);
		vi m = stableMarriage(a, b);
		sort(all(m));
		rep(i,0,n) assert(m[i] == i);
	}
	cout << "OK" << endl;
}
