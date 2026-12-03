/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Howard Hinnant, chrono-compatible date algorithms
 * Description: Proleptic Gregorian calendar. toDay(y, m, d) = days since
 *  1970-01-01 (negative before; m, d 1-indexed; year 0 = 1 BC, negative
 *  years ok); fromDay is its inverse, returning \{y, m, d\}.
 *  weekday(z) of day number z: 0 = Sunday, ..., 6 = Saturday.
 *  Add n days: fromDay(toDay(y, m, d) + n). Valid for |y| < 1e12.
 * Usage: weekday(toDay(2026, 12, 13)) == 0; // Sunday
 * Time: O(1)
 * Status: stress-tested: day-by-day walk over years -1000..3000 vs
 *  independent month table, round-trip for random |z| < 4e14 (about
 *  1e12 years), 400-year period, known weekdays; 1e7 round trips 0.1s
 */
#pragma once

ll toDay(ll y, ll m, ll d) {
	y -= m <= 2;
	ll e = (y >= 0 ? y : y - 399) / 400, ye = y - e * 400;
	ll dy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	return e * 146097 + ye*365 + ye/4 - ye/100 + dy - 719468;
}
array<ll, 3> fromDay(ll z) {
	z += 719468;
	ll e = (z >= 0 ? z : z - 146096) / 146097, de = z - e * 146097;
	ll ye = (de - de/1460 + de/36524 - de/146096) / 365;
	ll dy = de - (365*ye + ye/4 - ye/100), mp = (5*dy + 2) / 153;
	ll m = mp < 10 ? mp + 3 : mp - 9;
	return {ye + e * 400 + (m <= 2), m, dy - (153*mp + 2)/5 + 1};
}
int weekday(ll z) { return int(((z + 4) % 7 + 7) % 7); }
bool leap(ll y) { return y % 4 == 0 && (y % 100 || y % 400 == 0); }
int dim(ll y, int m) { // days in month m of year y
	return m == 2 ? 28 + leap(y) : 30 + ((m + (m > 7)) & 1);
}
