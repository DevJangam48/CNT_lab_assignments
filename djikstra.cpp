#include <bits/stdc++.h>
using namespace std;

class Graph {
    int V; // number of vertices
    vector<vector<pair<int, int>>> adj; // adjacency list: node -> (neighbor, weight)

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // undirected (OSPF is bidirectional)
    }

    void dijkstra(int src) {
        vector<int> dist(V, INT_MAX);
        vector<int> parent(V, -1);
        dist[src] = 0;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, src});

        while (!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();

            if (d > dist[u]) continue;

            for (auto [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        // Print results
        
        for (int i = 0; i < V; i++) {
            if (i == src) continue;
            cout << "To Vertex " << i << " : Cost = " << dist[i] << " | Path: ";

            // reconstruct path
            vector<int> path;
            for (int v = i; v != -1; v = parent[v])
                path.push_back(v);
            reverse(path.begin(), path.end());

            for (int j = 0; j < path.size(); j++) {
                cout << path[j];
                if (j < path.size() - 1) cout << " -> ";
            }
            cout << "\n";
        }
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V);
    cout << "Enter edges (u v w) \n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    int src;
    cout << "Enter source vertex: ";
    cin >> src;

    g.dijkstra(src);

    return 0;
}
