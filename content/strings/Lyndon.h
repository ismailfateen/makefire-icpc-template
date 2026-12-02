/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Duval, Factorizing words over an ordered alphabet (1983)
 * Description: Lyndon factorization: splits s into $s = w_1 w_2 \dots w_k$
 *  with each $w_i$ a Lyndon word (strictly smaller than all its proper
 *  suffixes) and $w_1 \ge w_2 \ge \dots \ge w_k$; it is unique.
 *  Returns the start index of each factor (0-indexed, increasing;
 *  factor i is [r[i], r[i+1]) with r[k] = n). Empty for empty s.
 *  The last factor is the smallest suffix of s that is a Lyndon word.
 * Usage: vi r = duval("abaab"); // {0, 2}: ab|aab
 * Time: O(n)
 * Status: stress-tested against brute force
 */
#pragma once

vi duval(const string& s) {
	int n = sz(s), i = 0;
	vi r;
	while (i < n) {
		int j = i + 1, k = i;
		for (; j < n && s[k] <= s[j]; j++)
			k = s[k] < s[j] ? i : k + 1;
		for (; i <= k; i += j - k) r.push_back(i);
	}
	return r;
}
