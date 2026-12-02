/**
 * Author: Simon Lindholm
 * Date: 2015-02-18
 * License: CC0
 * Source: marian's (TC) code
 * Description: Aho-Corasick automaton, used for multiple pattern matching over the
 *  alphabet [first, first+alpha) (default 'A'..'Z': change the enum!).
 *  Initialize with AhoCorasick ac(patterns); the automaton start node will be at index 0.
 *  Patterns are numbered 0..sz(pat)-1. Duplicate patterns are allowed; empty
 *  patterns are not.
 *  find(word)[i] = index of the longest pattern ending at position i of word
 *  (inclusive), or -1 if none (for duplicates, the last index).
 *  findAll(pat, word)[i] = indices of all patterns that start at position i,
 *  shortest first (pass the same pat as to the constructor).
 *  nmatches = number of patterns (with multiplicity) that are suffixes of the
 *  node's string; the commented count in find totals all matches.
 *  To find the longest words that start at each position, reverse all input.
 *  For large alphabets, split each symbol into chunks, with sentinel bits for symbol boundaries.
 * Usage: AhoCorasick ac(pats); vi r = ac.find(text);
 *  vector<vi> st = ac.findAll(pats, text);
 * Time: build O(26N), N = total pattern length; find O(|word|);
 *  findAll O(|word| + M), M = number of matches ($\le |word| \sqrt{2N}$ if no
 *  duplicate patterns).
 * Status: stress-tested
 */
#pragma once

struct AhoCorasick {
	enum {alpha = 26, first = 'A'}; // change this!
	struct Node {
		// (nmatches is optional)
		int back, next[alpha], start = -1, end = -1, nmatches = 0;
		Node(int v) { memset(next, v, sizeof(next)); }
	};
	vector<Node> N;
	vi backp;
	void insert(string& s, int j) {
		assert(!s.empty());
		int n = 0;
		for (char c : s) {
			int& m = N[n].next[c - first];
			if (m == -1) { n = m = sz(N); N.emplace_back(-1); }
			else n = m;
		}
		if (N[n].end == -1) N[n].start = j;
		backp.push_back(N[n].end);
		N[n].end = j;
		N[n].nmatches++;
	}
	AhoCorasick(vector<string>& pat) : N(1, -1) {
		rep(i,0,sz(pat)) insert(pat[i], i);
		N[0].back = sz(N);
		N.emplace_back(0);

		queue<int> q;
		for (q.push(0); !q.empty(); q.pop()) {
			int n = q.front(), prev = N[n].back;
			rep(i,0,alpha) {
				int &ed = N[n].next[i], y = N[prev].next[i];
				if (ed == -1) ed = y;
				else {
					N[ed].back = y;
					(N[ed].end == -1 ? N[ed].end : backp[N[ed].start])
						= N[y].end;
					N[ed].nmatches += N[y].nmatches;
					q.push(ed);
				}
			}
		}
	}
	vi find(string word) {
		int n = 0;
		vi res; // ll count = 0;
		for (char c : word) {
			n = N[n].next[c - first];
			res.push_back(N[n].end);
			// count += N[n].nmatches;
		}
		return res;
	}
	vector<vi> findAll(vector<string>& pat, string word) {
		vi r = find(word);
		vector<vi> res(sz(word));
		rep(i,0,sz(word)) {
			int ind = r[i];
			while (ind != -1) {
				res[i - sz(pat[ind]) + 1].push_back(ind);
				ind = backp[ind];
			}
		}
		return res;
	}
};
