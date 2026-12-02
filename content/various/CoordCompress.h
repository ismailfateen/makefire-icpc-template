/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Coordinate compression. Replaces each a[i] by its rank among the
 *  distinct values (0-indexed, equal values get equal ranks) and returns the
 *  sorted distinct values, so v[a[i]] is the original. For values not in a,
 *  lower\_bound gives the first rank $\ge x$. Inline version: sort, unique+erase,
 *  then lower\_bound(all(v), x) - v.begin().
 * Usage: vi a = {50, 10, 50, 7}; vi v = compress(a); // a = {2, 1, 2, 0}, v = {7, 10, 50}
 * Time: O(N \log N)
 * Status: stress-tested against brute force
 */
#pragma once

template<class T> vector<T> compress(vector<T>& a) {
	vector<T> v = a;
	sort(all(v)); v.erase(unique(all(v)), v.end());
	for (auto& x : a) x = lower_bound(all(v), x) - v.begin();
	return v;
}
