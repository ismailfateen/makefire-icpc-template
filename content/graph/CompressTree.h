/**
 * Author: Simon Lindholm
 * Date: 2016-01-14
 * License: CC0
 * Description: Virtual tree: given a tree rooted at 0 (via LCA.h), depth[v] =
 *  depth of v in it, and a subset S of nodes, builds the minimal tree containing
 *  S and all pairwise LCAs (at most $|S|-1$ extra nodes), with paths compressed
 *  to single edges. Returns one \{par, v, len\} per virtual node v except the
 *  root (original indices, parents come first), len = depth[v] - depth[par].
 *  The virtual root is the LCA of S; |S| $\le 1$ gives an empty list.
 * Usage: LCA lca(g); auto vt = compressTree(lca, S, depth);
 *  for (auto [p, v, len] : vt) adj[p].push_back(v);
 * Time: $O(|S| \log |S|)$
 * Status: CF; stress-tested vs definition (all pairwise LCAs, nearest
 *  ancestor in set; n<=14, |S|=0..n+2 with duplicates, root in S,
 *  parents-first order checked); n=2e5 depth 1e5, 2000x|S|=100 0.03s
 */
#pragma once

#include "LCA.h"

typedef vector<pair<int, int>> vpi;
vector<array<int,3>>compressTree(LCA& lca,const vi&subset,const vi&depth){
    vi li=subset,&T=lca.time;
    auto cmp=[&](int a,int b){return T[a] < T[b];};
    sort(all(li),cmp);
    int m=sz(li)-1;
    rep(i,0,m){
        int a=li[i],b=li[i+1];
        li.push_back(lca.lca(a,b));
    }
    sort(all(li),cmp);
    li.erase(unique(all(li)),end(li));
    vector<array<int,3>> ret={};
    rep(i,0,sz(li)-1){
        int a=li[i],b=li[i+1];
        ret.push_back({lca.lca(a,b),b,depth[b]-depth[lca.lca(a,b)]});
    }
    return ret;
}