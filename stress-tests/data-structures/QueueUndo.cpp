#include "../utilities/template.h"
mt19937_64 rng(17);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/UnionFindRollback.h"
#include "../../content/data-structures/QueueUndo.h"

ll adds = 0;
struct UF : RollbackUF { using RollbackUF::RollbackUF;
	void add(pii e) { adds++; join(e.first, e.second); } };

// brute: components of the edges currently in the queue
vi comps(int n, const deque<pii>& es) {
	vi c(n, -1);
	vector<vi> g(n);
	for (auto [a, b] : es) g[a].push_back(b), g[b].push_back(a);
	rep(s,0,n) if (c[s] < 0) {
		vi st{s}; c[s] = s;
		while (sz(st)) { int v = st.back(); st.pop_back();
			for (int u : g[v]) if (c[u] < 0) c[u] = s, st.push_back(u); }
	}
	return c;
}

int main() {
	rep(it,0,4000) {
		int n = (int)rnd(1, 8), ops = (int)rnd(0, 300);
		int pp = (int)rnd(20, 80); // push probability
		QueueUndo<UF, pii> q(UF{n});
		deque<pii> es;
		rep(o,0,ops) {
			if (es.empty() || (int)rnd(0, 99) < pp) {
				pii e((int)rnd(0, n - 1), (int)rnd(0, n - 1));
				q.push(e); es.push_back(e);
			} else q.pop(), es.pop_front();
			assert(sz(q.s) == sz(es));
			vi c = comps(n, es);
			rep(a,0,n) rep(b,0,n) assert((q.d.find(a) == q.d.find(b)) == (c[a] == c[b]));
			rep(a,0,n) assert(q.d.size(a) == (int)count(all(c), c[a]));
		}
		while (sz(es)) { q.pop(), es.pop_front(); } // drain to empty
		rep(a,0,n) assert(q.d.find(a) == a && q.na == 0);
	}
#ifndef SAN
	int n = 200000, ops = 1000000;
	QueueUndo<UF, pii> q(UF{n});
	adds = 0;
	int len = 0; ll h = 0;
	auto t0 = clock();
	rep(o,0,ops) {
		if (len == 0 || rng() % 2) q.push({(int)(rng() % n), (int)(rng() % n)}), len++;
		else q.pop(), len--;
		h += q.d.find((int)(rng() % n));
	}
	fprintf(stderr, "1e6 random push/pop/find, n=2e5: %.3fs, %.2f adds/op (%lld)\n", (double)(clock() - t0) / CLOCKS_PER_SEC, (double)adds / ops, h);
	for (int W : {1000, 100000}) { // sliding window: pop when size > W
		q = QueueUndo<UF, pii>(UF{n}); adds = 0;
		t0 = clock();
		rep(o,0,ops) {
			q.push({(int)(rng() % n), (int)(rng() % n)});
			if (o >= W) q.pop();
		}
		fprintf(stderr, "1e6 pushes, window %d: %.3fs, %.2f adds/push\n", W, (double)(clock() - t0) / CLOCKS_PER_SEC, (double)adds / ops);
	}
#endif
	cout << "Tests passed!" << endl;
}
