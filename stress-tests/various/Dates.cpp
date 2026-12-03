#include "../utilities/template.h"
#include "../../content/various/Dates.h"

int main() {
	// day-by-day walk, independent of the formulas
	ll z = toDay(-1000, 1, 1);
	int w = weekday(z);
	for (ll y = -1000; y <= 3000; y++) {
		int L = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
		int tab[] = {31, 28 + L, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
		rep(m,1,13) assert(dim(y, m) == tab[m-1]);
		rep(m,1,13) rep(d,1,dim(y, m)+1) {
			assert(toDay(y, m, d) == z);
			auto r = fromDay(z);
			assert(r[0] == y && r[1] == m && r[2] == d);
			assert(weekday(z) == w);
			z++, w = (w + 1) % 7;
		}
		assert(toDay(y + 1, 1, 1) == z);
	}
	// leap years: 1900 no, 2000 yes, 2024 yes, 2100 no, 0 yes, -4 yes
	assert(!leap(1900) && leap(2000) && leap(2024) && !leap(2100));
	assert(leap(0) && leap(-4) && !leap(-100) && leap(-400));
	assert(toDay(1970, 1, 1) == 0 && weekday(0) == 4); // Thursday
	assert(weekday(toDay(2000, 1, 1)) == 6); // Saturday
	assert(weekday(toDay(2026, 12, 13)) == 0); // Sunday
	assert(weekday(toDay(1, 1, 1)) == 1); // Monday (proleptic)
	assert(weekday(toDay(1600, 1, 1)) == 6); // Saturday
	assert(toDay(2000, 3, 1) - toDay(2000, 2, 1) == 29);
	assert(toDay(1900, 3, 1) - toDay(1900, 2, 1) == 28);
	assert(toDay(2001, 1, 1) - toDay(2000, 1, 1) == 366);
	assert(toDay(1, 1, 1) == -719162);
	// 400-year cycle = 146097 days, keep weekday
	auto r0 = fromDay(toDay(2026, 12, 3) + 100);
	assert(r0[0] == 2027 && r0[1] == 3 && r0[2] == 13);
	mt19937_64 rng(1);
	rep(it,0,2000000) {
		ll zz = (ll)(rng() % 800000000000000ULL) - 400000000000000LL;
		if (it % 2) zz = (ll)(rng() % 800000000) - 400000000;
		auto r = fromDay(zz);
		assert(1 <= r[1] && r[1] <= 12);
		assert(1 <= r[2] && r[2] <= dim(r[0], (int)r[1]));
		assert(toDay(r[0], r[1], r[2]) == zz);
		ll y = r[0] + 400 * (ll)(rng() % 1000);
		assert(toDay(y, r[1], r[2]) - zz == (y - r[0]) / 400 * 146097);
	}
	auto t = clock();
	ll s = 0;
	rep(i,0,10000000) { auto r = fromDay(i); s += toDay(r[0], r[1], r[2]); }
	assert(s == 49999995000000LL);
	cout << "1e7 round trips: " << (double)(clock()-t)/CLOCKS_PER_SEC
		<< "s" << endl;
	cout << "Tests passed!" << endl;
}
