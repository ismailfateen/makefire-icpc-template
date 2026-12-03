/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (half-edge face tracing)
 * Description: Faces of a planar straight-line embedding: points p
 *  (distinct, $|x|,|y| \le 10^9$), edges ed (0-indexed, no loops or
 *  duplicates; segments meet only at shared ends). Half-edge 2i is
 *  ed[i] forward, 2i+1 backward; f[h] = id of the face on its left.
 *  Returns boundary walks (one per face and component on it): fc[j] =
 *  vertex cycle, ar[j] = twice signed area. Bounded faces: CCW, ar>0;
 *  each component with edges has exactly one walk with ar <= 0 (its
 *  outer boundary, CW; a tree gives one walk, ar = 0). Holes: the
 *  outer walk of a component nested in a face is separate (point
 *  location needed to attach it). With C components, Ce of them
 *  with edges: F = sz(fc) - Ce + 1 faces and V - E + F = 1 + C.
 * Usage: PlanarFaces pf(p, ed); rep(j,0,sz(pf.fc)) if (pf.ar[j] > 0)..
 * Time: $O(E \log E)$
 * Status: stress-tested on 2e4 random non-crossing graphs on small
 *  grids (n<=12; trees, isolated points, collinear points, nested
 *  components): each half-edge in one walk, Euler formula, area sum
 *  per component = 0, winding numbers at random points (one bounded
 *  face per enclosing component), same result scaled to |coord| 1e9;
 *  k x k grids exact (k=1..450); E=4e5 grid 0.08s
 */
#pragma once

struct PlanarFaces {
	typedef pair<ll, ll> P;
	vi f; vector<vi> fc; vector<ll> ar;
	PlanarFaces(vector<P>& p, vector<pii>& ed) : f(2 * sz(ed), -1) {
		int n = sz(p), m = 2 * sz(ed);
		vector<vi> out(n); vi to(m), nx(m);
		rep(i,0,sz(ed)) {
			auto [a, b] = ed[i];
			to[2*i] = b, to[2*i+1] = a;
			out[a].push_back(2*i), out[b].push_back(2*i+1);
		}
		rep(v,0,n) {
			auto d = [&](int h) {
				return P(p[to[h]].first - p[v].first,
					p[to[h]].second - p[v].second);
			};
			auto half = [](P a) {
				return a.second < 0 || (!a.second && a.first < 0);
			};
			sort(all(out[v]), [&](int g, int h) {
				P a = d(g), b = d(h);
				if (half(a) != half(b)) return half(a) < half(b);
				return a.first * b.second - a.second * b.first > 0;
			});
			int k = sz(out[v]);
			rep(j,0,k) nx[out[v][j] ^ 1] = out[v][(j + k - 1) % k];
		}
		rep(h,0,m) if (f[h] < 0) {
			vi c; __int128 s = 0;
			for (int e = h; f[e] < 0; e = nx[e]) {
				f[e] = sz(fc);
				P a = p[to[e ^ 1]], b = p[to[e]];
				c.push_back(to[e ^ 1]);
				s += (__int128)a.first * b.second
					- (__int128)a.second * b.first;
			}
			fc.push_back(c), ar.push_back((ll)s);
		}
	}
};
