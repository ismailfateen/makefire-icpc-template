#pragma once

struct OfflineSeg2DSum {
	typedef ll T;
	static constexpr T unit = 0;
	T f(T a, T b) { return a + b; }
	int n; vi xs; vector<vi> ys; vector<vector<T>> t;
	OfflineSeg2DSum(vector<pii> p) { // every (x, y) that will ever be updated
		for (auto& [x, y] : p) xs.push_back(x), swap(x, y);
		sort(all(xs)); xs.erase(unique(all(xs)), xs.end());
		sort(all(p)); // by y
		n = sz(xs); ys.resize(2 * n); t.resize(2 * n);
		for (auto [y, x] : p)
			for (int i = id(xs, x) + n; i; i /= 2)
				if (ys[i].empty() || ys[i].back() != y) ys[i].push_back(y);
		rep(i, 0, 2 * n) t[i].assign(2 * sz(ys[i]), unit);
	}
	int id(vi& v, int x) { return int(lower_bound(all(v), x) - v.begin()); }
	T get(int i, int y) { // value at row y in x-node i
		int j = id(ys[i], y);
		return j < sz(ys[i]) && ys[i][j] == y ? t[i][j + sz(ys[i])] : unit;
	}
	void upd(int x, int y, T v) { // a[x][y] = v
		for (int i = id(xs, x) + n; i; i /= 2) {
			int j = id(ys[i], y) + sz(ys[i]);
			for (t[i][j] = v; j /= 2; ) t[i][j] = f(t[i][2 * j], t[i][2 * j + 1]);
			if (i > 1) v = f(v, get(i ^ 1, y)); // value for the parent
		}
	}
	T row(int i, int y1, int y2) { // x-node i, y1 <= y < y2
		T a = unit; int m = sz(ys[i]), l = id(ys[i], y1) + m, r = id(ys[i], y2) + m;
		for (; l < r; l /= 2, r /= 2) {
			if (l % 2) a = f(a, t[i][l++]);
			if (r % 2) a = f(a, t[i][--r]);
		}
		return a;
	}
	T query(int x1, int x2, int y1, int y2) { // x1 <= x < x2, y1 <= y < y2
		T a = unit; int l = id(xs, x1) + n, r = id(xs, x2) + n;
		for (; l < r; l /= 2, r /= 2) {
			if (l % 2) a = f(a, row(l++, y1, y2));
			if (r % 2) a = f(a, row(--r, y1, y2));
		}
		return a;
	}
};
