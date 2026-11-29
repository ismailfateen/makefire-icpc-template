/**
 * Author: Simon Lindholm
 * Date: 2016-01-14
 * License: CC0
 * Description: Given a rooted tree and a subset S of nodes, compute the minimal
 * subtree that contains all the nodes by adding all (at most $|S|-1$)
 * pairwise LCA's and compressing edges.
 * Returns a list of (par, orig\_index) representing a tree rooted at 0.
 * The root points to itself.
 * Time: $O(|S| \log |S|)$
 * Status: Tested at CodeForces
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