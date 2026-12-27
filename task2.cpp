#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    int V, E;
    cin >> V >> E;
    vector<vector<pair<int,int>>> adj(V);
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    int src, dest;
    cin >> src >> dest;

    // Bonus: an optional blocked road "u v" at the end of the input
    int bu = -1, bv = -1;
    if (cin >> bu >> bv)
        cout << "Blocked road: " << bu << " - " << bv << "\n";

    vector<int> dist(V, INT_MAX), parent(V, -1);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;          // outdated heap entry
        if (u == dest) break;               // destination is final
        for (auto [v, w] : adj[u]) {
            if ((u == bu && v == bv) || (u == bv && v == bu)) continue;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[dest] == INT_MAX) {
        cout << "No route available\n";
        return 0;
    }
    vector<int> path;
    for (int x = dest; x != -1; x = parent[x]) path.push_back(x);
    reverse(path.begin(), path.end());

    cout << "Shortest Travel Time: " << dist[dest] << " minutes\n";
    cout << "Route: ";
    for (size_t i = 0; i < path.size(); i++)
        cout << (i ? " -> " : "") << path[i];
    cout << "\n";
}
