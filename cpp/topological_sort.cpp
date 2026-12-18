#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

enum Color { WHITE = 0, GRAY = 1, BLACK = 2 };

// Performs DFS from vertex u; returns false immediately if a directed cycle is detected.
bool dfsVisit(int u, const vector<vector<int>>& adj, vector<Color>& color, vector<int>& finishOrder) {
    color[u] = GRAY; // Mark vertex as active on the recursion stack.

    for (int v : adj[u]) {
        if (color[v] == GRAY) {
            // Back-edge to an active ancestor proves a directed cycle exists.
            return false;
        }
        if (color[v] == WHITE) {
            if (!dfsVisit(v, adj, color, finishOrder)) {
                return false;
            }
        }
    }

    color[u] = BLACK; // All outgoing dependencies are resolved.
    finishOrder.push_back(u);
    return true;
}

bool topologicalSortDFS(int V, const vector<vector<int>>& adj, vector<int>& topoOrder) {
    vector<Color> color(V, WHITE);
    vector<int> finishOrder;
    finishOrder.reserve(V);

    for (int u = 0; u < V; ++u) {
        if (color[u] == WHITE) {
            if (!dfsVisit(u, adj, color, finishOrder)) {
                return false;
            }
        }
    }

    // Reversing finish order places every prerequisite u before dependent v.
    reverse(finishOrder.begin(), finishOrder.end());
    topoOrder = move(finishOrder);
    return true;
}

int main() {
    int V, E;
    cout << "Enter number of vertices V and edges E: ";
    if (!(cin >> V >> E) || V <= 0 || E < 0) return 0;

    vector<vector<int>> adj(V);
    cout << "Enter " << E << " directed edges (u v):\n";
    for (int i = 0; i < E; ++i) {
        int u, v;
        cin >> u >> v;
        if (u >= 0 && u < V && v >= 0 && v < V) {
            adj[u].push_back(v);
        }
    }

    vector<int> order;
    if (topologicalSortDFS(V, adj, order)) {
        cout << "Topological Order: ";
        for (size_t i = 0; i < order.size(); ++i) {
            cout << order[i] << (i + 1 == order.size() ? "" : " -> ");
        }
        cout << "\n";
    } else {
        cout << "Cycle detected: no topological ordering exists.\n";
    }
    return 0;
}
