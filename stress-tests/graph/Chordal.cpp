#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/Chordal.h"

bool bruteChordal(int n, vector<vector<char>> A) {
	vector<char> alive(n, 1);
	rep(k,0,n) {
		int found = -1;
		rep(v,0,n) if (alive[v] && found < 0) {
			bool ok = 1;
			rep(a,0,n) rep(b,0,n) if (a != b && alive[a] && alive[b] && A[v][a] && A[v][b] && !A[a][b]) ok = 0;
			if (ok) found = v;
		}
		if (found < 0) return 0;
		alive[found] = 0;
	}
	return 1;
}

int main() {
	int ch = 0;
	rep(it,0,20000) {
		int n = (int)rnd(0, 8);
		vector<vector<char>> A(n, vector<char>(n));
		if (it % 2) {
			int pr = (int)rnd(0, 100);
			rep(i,0,n) rep(j,0,i) if (rnd(0, 99) < pr) A[i][j] = A[j][i] = 1;
		} else {
			// random chordal: new vertex attaches to a clique
			vi perm(n); iota(all(perm), 0); shuffle(all(perm), rng);
			rep(i,1,n) {
				int v = perm[i], c = perm[rnd(0, i - 1)];
				vi cl = {c};
				rep(j,0,i) if (perm[j] != c && A[c][perm[j]] && rnd(0, 1)) {
					bool ok = 1;
					for (int x : cl) if (!A[x][perm[j]]) ok = 0;
					if (ok) cl.push_back(perm[j]);
				}
				if (rnd(0, 5) == 0) cl.clear();
				for (int x : cl) A[v][x] = A[x][v] = 1;
			}
		}
		vector<vi> g(n);
		rep(i,0,n) rep(j,0,n) if (A[i][j]) g[i].push_back(j);
		rep(i,0,n) shuffle(all(g[i]), rng);
		bool b = bruteChordal(n, A);
		vi ord = chordal(g);
		assert(b == (sz(ord) == n));
		if (b) {
			ch++;
			vi pos(n);
			rep(i,0,n) pos[ord[i]] = i;
			rep(v,0,n) rep(a,0,n) rep(c,0,n) if (a != c && A[v][a] && A[v][c] && pos[a] > pos[v] && pos[c] > pos[v]) assert(A[a][c]);
		}
	}
	{
		int n = 200000;
		vector<vi> g(n);
		rep(i,1,n) { int p = (int)rnd(0, i - 1); g[i].push_back(p), g[p].push_back(i); }
		assert(sz(chordal(g)) == n);
		g[0].push_back(n - 1), g[n - 1].push_back(0);
		cout << sz(chordal(g)) << endl;
	}
	cout << "OK " << ch << endl;
}
