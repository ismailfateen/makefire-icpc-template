/**
 * Author: Ismail Fateen
 * Date: 2026-09-05
 * License: CC0
 * Source: ChatGPT
 * Description: Given undirected graph (edges added through addEdge)
 * finds bridges and articulation points. Edge $i$ ($0$ based, indexed by insertion order) is a bridge iff $\text{bridge}_i$ is true
 * Similarly, node $u$ is an articulation point iff $\text{cut}_u$ is true.
 * Time: addEdge $O(1)$, constrcutor $O(n)$, run $O(n + m)$
 * Status: Tested at cses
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
