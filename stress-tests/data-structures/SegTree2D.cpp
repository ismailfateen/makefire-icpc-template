#include "../utilities/template.h"

#include "../../content/data-structures/SegTree2D.h"

namespace sum2d {
struct Seg2D {
	typedef ll T;
	static constexpr T unit = 0;
	T f(T a, T b) { return a + b; }
	int n, m; vector<vector<T>> t;
	Seg2D(int n, int m) : n(n), m(m), t(2 * n, vector<T>(2 * m, unit)) {}
	void upd(int x, int y, T v) {
		x += n, y += m;
		t[x][y] = v;
		for (int j = y / 2; j; j /= 2) t[x][j] = f(t[x][2 * j], t[x][2 * j + 1]);
		for (x /= 2; x; x /= 2)
			for (int j = y; j; j /= 2) t[x][j] = f(t[2 * x][j], t[2 * x + 1][j]);
	}
	T row(int x, int l, int r) {
		T a = unit, b = unit;
		for (l += m, r += m; l < r; l /= 2, r /= 2) {
			if (l % 2) a = f(a, t[x][l++]);
			if (r % 2) b = f(t[x][--r], b);
		}
		return f(a, b);
	}
	T query(int x1, int x2, int y1, int y2) {
		T a = unit, b = unit;
		for (x1 += n, x2 += n; x1 < x2; x1 /= 2, x2 /= 2) {
			if (x1 % 2) a = f(a, row(x1++, y1, y2));
			if (x2 % 2) b = f(row(--x2, y1, y2), b);
		}
		return f(a, b);
	}
};
}

mt19937 rng(7);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }

int main() {
	rep(it, 0, 4000) {
		int n = rnd(1, 9), m = rnd(1, 9);
		Seg2D st(n, m); sum2d::Seg2D ss(n, m);
		vector<vector<ll>> a(n, vector<ll>(m, LLONG_MAX)), s(n, vector<ll>(m, 0));
		rep(o, 0, 60) {
			int x = rnd(0, n - 1), y = rnd(0, m - 1); ll v = rnd(-1000, 1000);
			st.upd(x, y, v); ss.upd(x, y, v); a[x][y] = v; s[x][y] = v;
			int x1 = rnd(0, n), x2 = rnd(0, n), y1 = rnd(0, m), y2 = rnd(0, m);
			if (rnd(0, 3)) { if (x1 > x2) swap(x1, x2); if (y1 > y2) swap(y1, y2); }
			ll mn = LLONG_MAX, sm = 0;
			rep(i, x1, x2) rep(j, y1, y2) mn = min(mn, a[i][j]), sm += s[i][j];
			assert(st.query(x1, x2, y1, y2) == mn);
			assert(ss.query(x1, x2, y1, y2) == sm);
		}
	}
	{
		auto t0 = chrono::steady_clock::now();
		int n = 1000, m = 1000; Seg2D st(n, m); ll chk = 0;
		rep(o, 0, 200000) {
			st.upd(rnd(0, n - 1), rnd(0, m - 1), rnd(-1e9, 1e9));
			int x1 = rnd(0, n), x2 = rnd(0, n), y1 = rnd(0, m), y2 = rnd(0, m);
			if (x1 > x2) swap(x1, x2); if (y1 > y2) swap(y1, y2);
			chk ^= st.query(x1, x2, y1, y2);
		}
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
