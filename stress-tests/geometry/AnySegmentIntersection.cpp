#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/geometry/AnySegmentIntersection.h"

bool brute(P a, P b, P c, P d) {
	auto o = [](P x, P y, P z) { return sgn(x.cross(y, z)); };
	if (o(a, b, c) * o(a, b, d) < 0 && o(c, d, a) * o(c, d, b) < 0) return true;
	return onSegment(a, b, c) || onSegment(a, b, d) || onSegment(c, d, a) || onSegment(c, d, b);
}

int main() {
	int found = 0;
	rep(it,0,300000) {
		int n = rnd(0, 7), C = rnd(1, 10);
		bool axis = rnd(0, 3) == 0;
		vector<pair<P, P>> s(n);
		for (auto& [a, b] : s) {
			a = P(rnd(-C, C), rnd(-C, C));
			int t = rnd(0, 5);
			if (t == 0) b = a;
			else if (axis && t <= 2) b = P(a.x, rnd(-C, C));
			else if (axis && t <= 4) b = P(rnd(-C, C), a.y);
			else b = P(rnd(-C, C), rnd(-C, C));
		}
		bool any = false;
		rep(i,0,n) rep(j,i+1,n) any |= brute(s[i].first, s[i].second, s[j].first, s[j].second);
		pii r = anyInter(s);
		if (!any) assert(r == pii(-1, -1));
		else {
			assert(r.first >= 0 && r.second >= 0 && r.first != r.second);
			assert(brute(s[r.first].first, s[r.first].second, s[r.second].first, s[r.second].second));
			found++;
		}
	}
	// many short segments, often disjoint
	int none = 0;
	rep(it,0,100000) {
		int n = rnd(2, 40), C = rnd(10, 60), L = rnd(1, 8);
		vector<pair<P, P>> s(n);
		for (auto& [a, b] : s) {
			a = P(rnd(-C, C), rnd(-C, C));
			b = a + P(rnd(-L, L), rnd(0, 3) ? rnd(-L, L) : 0);
			if (rnd(0, 3) == 0) b.x = a.x;
		}
		bool any = false;
		rep(i,0,n) rep(j,i+1,n) any |= brute(s[i].first, s[i].second, s[j].first, s[j].second);
		pii r = anyInter(s);
		assert(any == (r.first >= 0));
		if (any) assert(r.first != r.second && brute(s[r.first].first, s[r.first].second, s[r.second].first, s[r.second].second));
		else none++;
	}
	fprintf(stderr, "sparse disjoint cases %d\n", none);
	// big coordinates
	rep(it,0,100000) {
		int n = rnd(2, 6); ll C = 1e9;
		vector<pair<P, P>> s(n);
		for (auto& [a, b] : s) a = P(rnd(-C, C), rnd(-C, C)), b = P(rnd(-C, C), rnd(-C, C));
		bool any = false;
		rep(i,0,n) rep(j,i+1,n) any |= brute(s[i].first, s[i].second, s[j].first, s[j].second);
		pii r = anyInter(s);
		assert(any == (r.first >= 0));
		if (any) assert(brute(s[r.first].first, s[r.first].second, s[r.second].first, s[r.second].second));
	}
	// large: n disjoint random slanted segments in separate rows, then one crossing
	{
		int n = 200000;
		vector<pair<P, P>> s;
		rep(i,0,n) {
			ll x = rnd(-1e8, 1e8), y = 10LL * i;
			s.push_back({P(x, y), P(x + rnd(0, 1e8), y + rnd(0, 5))});
		}
		shuffle(all(s), rng);
		auto t0 = clock();
		assert(anyInter(s) == pii(-1, -1));
		s.push_back({P(0, -1), P(0, 10LL * n)});
		pii r = anyInter(s);
		assert(r.first >= 0 && brute(s[r.first].first, s[r.first].second, s[r.second].first, s[r.second].second));
		fprintf(stderr, "large: %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
	}
	fprintf(stderr, "found %d\n", found);
	cout << "OK" << endl;
}
