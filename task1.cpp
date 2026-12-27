#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <set>
#include <tuple>
#include <numeric>
using namespace std;

struct Edge { int u, v, w; };

// Prim: grow one tree from vertex 0 using a min-heap of (weight, vertex, parent)
vector<Edge> prim(const vector<vector<pair<int,int>>>& adj) {
    vector<Edge> mst;
    vector<bool> inTree(adj.size(), false);
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<tuple<int,int,int>>> pq;
    pq.push({0, 0, -1});
    while (!pq.empty()) {
        auto [w, u, p] = pq.top(); pq.pop();
        if (inTree[u]) continue;
        inTree[u] = true;
        if (p != -1) mst.push_back({p, u, w});
        for (auto [v, wt] : adj[u])
            if (!inTree[v]) pq.push({wt, v, u});
    }
    return mst;
}

// Disjoint set (union-find) with path compression, used by Kruskal
int findRoot(vector<int>& par, int x) {
    return par[x] == x ? x : par[x] = findRoot(par, par[x]);
}

// Kruskal: take the cheapest edge that does not form a cycle
vector<Edge> kruskal(int n, vector<Edge> edges) {
    stable_sort(edges.begin(), edges.end(),
                [](const Edge& a, const Edge& b) { return a.w < b.w; });
    vector<int> par(n);
    iota(par.begin(), par.end(), 0);
    vector<Edge> mst;
    for (const Edge& e : edges) {
        int a = findRoot(par, e.u), b = findRoot(par, e.v);
        if (a != b) { par[a] = b; mst.push_back(e); }
    }
    return mst;
}

int printMST(const string& name, const vector<Edge>& mst) {
    int total = 0;
    cout << "\n" << name << "'s MST:\n";
    for (const Edge& e : mst) {
        cout << "  " << e.u << " - " << e.v << "  (weight " << e.w << ")\n";
        total += e.w;
    }
    cout << "Total cost: " << total << "\n";
    return total;
}

set<pair<int,int>> edgeSet(const vector<Edge>& mst) {
    set<pair<int,int>> s;
    for (const Edge& e : mst) s.insert({min(e.u, e.v), max(e.u, e.v)});
    return s;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int,int>>> adj(n);
    vector<Edge> edges;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }
    vector<Edge> p = prim(adj), k = kruskal(n, edges);
    int pc = printMST("Prim", p);
    int kc = printMST("Kruskal", k);
    cout << "\nComparison:\n";
    cout << "  Same total cost: " << (pc == kc ? "Yes" : "No") << "\n";
    cout << "  Identical edge set: " << (edgeSet(p) == edgeSet(k) ? "Yes" : "No") << "\n";
}
