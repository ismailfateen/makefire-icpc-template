#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/PlanarFaces.h"
#include "../../content/data-structures/UnionFind.h"

typedef pair<ll, ll> P;
ll cross(P o, P a, P b) {
	return (a.first - o.first) * (b.second - o.second) -
		(a.second - o.second) * (b.first - o.first);
}
int sgn(ll x) { return (x > 0) - (x < 0); }
bool onSeg(P a, P b, P q) { // q on closed segment ab
	return cross(a, b, q) == 0 && min(a.first, b.first) <= q.first &&
		q.first <= max(a.first, b.first) && min(a.second, b.second) <=
		q.second && q.second <= max(a.second, b.second);
}
bool closedInter(P a, P b, P c, P d) {
	int d1 = sgn(cross(a, b, c)), d2 = sgn(cross(a, b, d));
	int d3 = sgn(cross(c, d, a)), d4 = sgn(cross(c, d, b));
	if (d1 * d2 < 0 && d3 * d4 < 0) return 1;
	return onSeg(a, b, c) || onSeg(a, b, d) || onSeg(c, d, a) ||
		onSeg(c, d, b);
}
// can segment (u,v) be added to plane graph?
bool canAdd(vector<P>& p, vector<pii>& ed, int u, int v) {
	if (u == v) return 0;
	rep(w, 0, sz(p)) if (w != u && w != v && onSeg(p[u], p[v], p[w]))
		return 0;
	for (auto [a, b] : ed) {
		if (minmax(a, b) == minmax(u, v)) return 0;
		int sh = -1, x = -1, y = -1;
		if (a == u || a == v) sh = a, x = b;
		if (b == u || b == v) sh = b, x = a;
		if (sh >= 0) {
			y = sh == u ? v : u;
			P s = p[sh], X = p[x], Y = p[y];
			ll dot = (X.first - s.first) * (Y.first - s.first) +
				(X.second - s.second) * (Y.second - s.second);
			if (cross(s, X, Y) == 0 && dot > 0) return 0;
		} else if (closedInter(p[a], p[b], p[u], p[v])) return 0;
	}
	return 1;
}

// winding number of closed walk c around q (q not on walk)
int winding(vector<P>& p, vi& c, P q) {
	int w = 0;
	rep(i, 0, sz(c)) {
		P a = p[c[i]], b = p[c[(i + 1) % sz(c)]];
		if (a.second <= q.second) {
			if (b.second > q.second && cross(a, b, q) > 0) w++;
		} else if (b.second <= q.second && cross(a, b, q) < 0) w--;
	}
	return w;
}

void check(vector<P>& p, vector<pii>& ed, PlanarFaces& pf, int nq) {
	int n = sz(p), m = sz(ed), T = sz(pf.fc);
	assert(sz(pf.f) == 2 * m && sz(pf.ar) == T);
	vi cntF(T); int tot = 0;
	for (int x : pf.f) assert(0 <= x && x < T), cntF[x]++;
	rep(j, 0, T) assert(cntF[j] == sz(pf.fc[j])), tot += sz(pf.fc[j]);
	assert(tot == 2 * m);
	// walk j must use half-edges with face j: check consecutive pairs
	map<pii, vi> he;
	rep(i, 0, m) he[ed[i]].push_back(2 * i),
		he[{ed[i].second, ed[i].first}].push_back(2 * i + 1);
	rep(j, 0, T) {
		auto& c = pf.fc[j];
		rep(i, 0, sz(c)) {
			pii k{c[i], c[(i + 1) % sz(c)]};
			assert(he.count(k));
			bool ok = 0;
			for (int h : he[k]) ok |= pf.f[h] == j;
			assert(ok);
		}
	}
	UF uf(n);
	for (auto [a, b] : ed) uf.join(a, b);
	int C = 0, Ce = 0;
	vi hasE(n);
	for (auto [a, b] : ed) hasE[uf.find(a)] = 1;
	rep(v, 0, n) if (uf.find(v) == v) C++, Ce += hasE[v];
	int F = T - Ce + 1;
	assert(n - m + F == 1 + C);
	map<int, __int128> areaSum; map<int, int> outerCnt;
	vi compOf(T);
	rep(j, 0, T) {
		int r = uf.find(pf.fc[j][0]);
		compOf[j] = r;
		for (int v : pf.fc[j]) assert(uf.find(v) == r);
		areaSum[r] += pf.ar[j];
		if (pf.ar[j] <= 0) outerCnt[r]++;
	}
	for (auto [r, s] : areaSum) assert(s == 0);
	rep(v, 0, n) if (uf.find(v) == v && hasE[v]) assert(outerCnt[v] == 1);
	// point location via winding numbers (coords are multiples of 21)
	rep(it, 0, nq) {
		ll lo = LLONG_MAX, hi = LLONG_MIN;
		for (auto [x, y] : p) lo = min({lo, x, y}), hi = max({hi, x, y});
		if (!n) break;
		P q{randIncl((int)(lo / 21) - 1, (int)(hi / 21) + 1) * 21 + 7,
			randIncl((int)(lo / 21) - 1, (int)(hi / 21) + 1) * 21 + 3};
		bool bad = 0;
		for (auto [a, b] : ed) bad |= onSeg(p[a], p[b], q);
		if (bad) continue;
		map<int, int> outW, inW;
		rep(j, 0, T) {
			int w = winding(p, pf.fc[j], q);
			if (pf.ar[j] > 0) assert(w == 0 || w == 1), inW[compOf[j]] += w;
			else assert(w == 0 || w == -1), outW[compOf[j]] += w;
		}
		for (auto [r, w] : outW) assert(inW[r] == -w);
	}
}

int main(int argc, char** argv) {
	srand(2024);
	bool san = argc > 1;
	ll stBounded = 0, stMulti = 0, stWalks = 0, stNested = 0;
	rep(it, 0, 20000) {
		int K = randIncl(1, 6), n = randIncl(0, min(12, (K + 1) * (K + 1)));
		bool frame = it % 4 == 1 && K >= 2; // outer square + inner stuff
		set<P> used; vector<P> p; vector<pii> ed;
		if (frame) {
			p = {{0, 0}, {K, 0}, {K, K}, {0, K}};
			ed = {{0, 1}, {1, 2}, {2, 3}, {3, 0}};
			used.insert(all(p));
			n = min(4 + randIncl(0, 8), 4 + (K - 1) * (K - 1));
		}
		while (sz(p) < n) {
			P q{randIncl(K), randIncl(K)};
			if (frame && (q.first % K == 0 || q.second % K == 0)) continue;
			if (used.insert(q).second) p.push_back(q);
		}
		int tries = n ? randIncl(0, it % 3 ? 60 : 8) : 0;
		bool tree = it % 5 == 0;
		UF uf(n);
		for (auto [a, b] : ed) uf.join(a, b);
		rep(t, 0, tries) {
			int u = randRange(n), v = randRange(n);
			if (tree && uf.sameSet(u, v)) continue;
			if (frame && (u < 4 || v < 4) && randBool()) continue;
			if (canAdd(p, ed, u, v)) ed.push_back({u, v}), uf.join(u, v);
		}
		shuffle(all(ed), mt19937(it));
		rep(i, 0, sz(ed)) if (randBool()) swap(ed[i].first, ed[i].second);
		vector<P> p21 = p;
		for (auto& [x, y] : p21) x *= 21, y *= 21;
		PlanarFaces pf(p21, ed);
		check(p21, ed, pf, 30);
		{ // stats: bounded faces, >1 comp with edges, nested comps
			int nb = 0, no = 0;
			for (ll a : pf.ar) nb += a > 0, no += a <= 0;
			stBounded += nb, stWalks += sz(pf.ar), stMulti += no > 1;
			UF u2(n); for (auto [x, y] : ed) u2.join(x, y);
			bool nest = 0; // a component lying inside another's face
			rep(j, 0, sz(pf.ar)) rep(i, 0, sz(pf.ar))
				if (pf.ar[j] <= 0 && pf.ar[i] > 0 &&
					!u2.sameSet(pf.fc[j][0], pf.fc[i][0]) &&
					winding(p21, pf.fc[i], p21[pf.fc[j][0]]) == 1) nest = 1;
			stNested += nest;
		}
		// same embedding scaled to |coord| <= 1e9: same walks, area*s^2
		ll s = 2000000000 / max(K, 1); // integer step
		vector<P> big = p;
		for (auto& [x, y] : big) x = -1000000000 + x * s,
			y = -1000000000 + y * s;
		PlanarFaces pb(big, ed);
		assert(pb.f == pf.f && pb.fc == pf.fc);
		rep(j, 0, sz(pf.ar)) assert((__int128)pb.ar[j] ==
			(__int128)pf.ar[j] / 441 * s * s);
	}
	cout << "random plane graphs ok: walks " << stWalks << ", bounded "
		<< stBounded << ", cases with >1 edge-component " << stMulti
		<< ", with a component nested in another's face " << stNested
		<< endl;
	if (san) { cout << "Tests passed!" << endl; return 0; }
	for (int k : {1, 2, 3, 10, 450}) { // k x k grid
		vector<P> p; vector<pii> ed;
		rep(i, 0, k) rep(j, 0, k) p.push_back({i, j});
		rep(i, 0, k) rep(j, 0, k) {
			if (i + 1 < k) ed.push_back({i * k + j, (i + 1) * k + j});
			if (j + 1 < k) ed.push_back({i * k + j, i * k + j + 1});
		}
		shuffle(all(ed), mt19937(k));
		auto t0 = clock();
		PlanarFaces pf(p, ed);
		double t = (double)(clock() - t0) / CLOCKS_PER_SEC;
		int bounded = 0, outer = 0;
		rep(j, 0, sz(pf.fc)) {
			if (pf.ar[j] > 0) assert(pf.ar[j] == 2 && sz(pf.fc[j]) == 4),
				bounded++;
			else outer++, assert(pf.ar[j] == -2LL * (k - 1) * (k - 1));
		}
		assert(bounded == (k - 1) * (k - 1) && outer == (k > 1));
		cout << "grid " << k << "x" << k << " E=" << sz(ed) << " " << t
			<< "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
