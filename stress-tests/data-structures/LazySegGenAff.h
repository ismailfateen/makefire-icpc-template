// Generated from content/data-structures/LazySegGen.h with the range-affine-mod-p S/F block, used by LazySegGen.cpp


struct LSeg {
	static const ll md = 998244353;
	struct S { ll sum; int len; };
	struct F { ll m, a; };
	static S op(S a, S b) { return {(a.sum + b.sum) % md, a.len + b.len}; }
	static S e() { return {0, 0}; }
	static S mapping(F f, S s) { return {(f.m * s.sum + f.a * s.len) % md, s.len}; }
	static F comp(F f, F g) { return {f.m * g.m % md, (f.m * g.a + f.a) % md}; }
	static F id() { return {1, 0}; }

	int n; vector<S> t; vector<F> lz;
	LSeg(const vector<S>& v) : n(sz(v)), t(4 * n), lz(4 * n, id()) { build(v, 1, 0, n); }
	void build(const vector<S>& v, int x, int l, int r) {
		if (r - l == 1) { t[x] = v[l]; return; }
		int m = (l + r) / 2;
		build(v, 2 * x, l, m); build(v, 2 * x + 1, m, r); t[x] = op(t[2 * x], t[2 * x + 1]);
	}
	void app(int x, F f) { t[x] = mapping(f, t[x]); lz[x] = comp(f, lz[x]); }
	void push(int x) { app(2 * x, lz[x]); app(2 * x + 1, lz[x]); lz[x] = id(); }
	void upd(int a, int b, F f, int x = 1, int l = 0, int r = -1) {
		if (r < 0) r = n;
		if (b <= l || r <= a) return;
		if (a <= l && r <= b) return app(x, f);
		push(x); int m = (l + r) / 2;
		upd(a, b, f, 2 * x, l, m); upd(a, b, f, 2 * x + 1, m, r);
		t[x] = op(t[2 * x], t[2 * x + 1]);
	}
	S query(int a, int b, int x = 1, int l = 0, int r = -1) {
		if (r < 0) r = n;
		if (b <= l || r <= a) return e();
		if (a <= l && r <= b) return t[x];
		push(x); int m = (l + r) / 2;
		return op(query(a, b, 2 * x, l, m), query(a, b, 2 * x + 1, m, r));
	}
	template<class G> int maxRight(int a, G g) { S acc = e(); return walk(a, g, acc, 1, 0, n); }
	template<class G> int walk(int a, G& g, S& acc, int x, int l, int r) {
		if (r <= a) return n;
		if (a <= l) {
			S s = op(acc, t[x]);
			if (g(s)) { acc = s; return n; }
			if (r - l == 1) return l;
		}
		push(x); int m = (l + r) / 2, res = walk(a, g, acc, 2 * x, l, m);
		return res < n ? res : walk(a, g, acc, 2 * x + 1, m, r);
	}
};
