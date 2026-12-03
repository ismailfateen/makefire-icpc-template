/**
 * Author: Ismail Fateen
 * Date: 2026-09-05
 * License: CC0
 * Source: ChatGPT
 * Description: Bridges and articulation points of an undirected graph on n nodes
 *  (0-indexed). addEdge(a, b) adds edge number i (0-based, in insertion order).
 *  After run(), bridge[i] is true iff edge i is a bridge, and cut[u] is true iff
 *  u is an articulation point. Multi-edges and self-loops are fine (edges are
 *  told apart by id). Recursive DFS, depth up to n, ~100 B stack per
 *  level: a 2e5-node path needs > 16 MB stack (crashes at Linux's
 *  default 8 MB; fine on judges with stack = memory limit).
 * Usage: Bridges b(n); b.addEdge(u, v); b.run(); if (b.bridge[i]) ...
 * Time: addEdge $O(1)$, constructor $O(n)$, run $O(n + m)$
 * Status: CSES; stress-tested vs remove-edge / remove-vertex component
 *  count (n<=10, n=1, multi-edges, self-loops, disconnected); n=2e5
 *  path + 1e5 random edges 0.09s (24 MB stack)
 */
#pragma once 

struct Bridges {
    vector<vector<pii>>adj;
    vi num,low;
    vector<bool>cut,bridge;
    int T=1;
    Bridges(int n) : adj(n),num(n),low(n),cut(n){};
    void addEdge(int a,int b){
        int id=sz(bridge);
        adj[a].push_back({b,id});
        adj[b].push_back({a,id});
        bridge.push_back(0);
    }
    void dfs(int u,int pe=-1){
        num[u]=low[u]=T++;
        int ch=0;
        for(auto[v,id]:adj[u]){
            if(id==pe)continue;
            if(!num[v]){
                dfs(v,id);
                low[u]=min(low[u],low[v]);
                if(low[v]>=num[u]&&pe!=-1)cut[u]=1;
                if(low[v]>num[u])bridge[id]=1;
                ch++;
            }else low[u]=min(low[u],num[v]);
        }
        if(pe==-1&&ch>1)cut[u]=1;
    }
    void run(){
        rep(i,0,sz(adj))if(!num[i])dfs(i);
    }
};
