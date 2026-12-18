#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

const long long INF = numeric_limits<long long>::max() / 4;

struct Node {
    vector<vector<long long>> reducedMatrix;
    vector<int> path;
    long long lowerBound;
    int vertex;
    int level;

    // Min-heap priority by lowest lower bound.
    bool operator>(const Node& other) const {
        return lowerBound > other.lowerBound;
    }
};

// Reduces each row and column so every reachable row/column contains at least one zero.
// Returns the total reduction cost added to the lower bound.
long long reduceMatrix(vector<vector<long long>>& mat) {
    int n = (int)mat.size();
    long long reduction = 0;

    // Row reduction
    for (int i = 0; i < n; ++i) {
        long long rowMin = INF;
        for (int j = 0; j < n; ++j) {
            rowMin = min(rowMin, mat[i][j]);
        }
        if (rowMin > 0 && rowMin < INF) {
            reduction += rowMin;
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] < INF) mat[i][j] -= rowMin;
            }
        }
    }

    // Column reduction
    for (int j = 0; j < n; ++j) {
        long long colMin = INF;
        for (int i = 0; i < n; ++i) {
            colMin = min(colMin, mat[i][j]);
        }
        if (colMin > 0 && colMin < INF) {
            reduction += colMin;
            for (int i = 0; i < n; ++i) {
                if (mat[i][j] < INF) mat[i][j] -= colMin;
            }
        }
    }
    return reduction;
}

struct TSPResult {
    long long minCost;
    vector<int> tour;
    long long expandedNodes;
    long long prunedNodes;
};

// Best-First Branch and Bound for Travelling Salesperson Problem (Reduced Matrix Bound).
TSPResult solveTSPBranchAndBound(const vector<vector<long long>>& costMatrix) {
    int n = (int)costMatrix.size();
    if (n == 0) return {0, {}, 0, 0};
    if (n == 1) return {0, {0, 0}, 1, 0};

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    Node root;
    root.reducedMatrix = costMatrix;
    for (int i = 0; i < n; ++i) root.reducedMatrix[i][i] = INF;
    root.lowerBound = reduceMatrix(root.reducedMatrix);
    root.path = {0};
    root.vertex = 0;
    root.level = 0;

    pq.push(root);

    long long bestCost = INF;
    vector<int> bestTour;
    long long expanded = 0;
    long long pruned = 0;

    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();

        // Prune if this state's optimistic lower bound cannot beat bestCost.
        if (curr.lowerBound >= bestCost) {
            ++pruned;
            continue;
        }
        ++expanded;

        int u = curr.vertex;
        if (curr.level == n - 1) {
            // Complete tour by returning to start city 0.
            long long returnCost = costMatrix[u][0];
            if (returnCost < INF) {
                long long totalCost = curr.lowerBound;
                // Note: curr.lowerBound already accounts for reduced edge costs;
                // verify exact tour sum from original matrix for clarity and safety.
                long long exactSum = returnCost;
                for (size_t k = 0; k + 1 < curr.path.size(); ++k) {
                    exactSum += costMatrix[curr.path[k]][curr.path[k + 1]];
                }
                totalCost = exactSum;
                if (totalCost < bestCost) {
                    bestCost = totalCost;
                    bestTour = curr.path;
                    bestTour.push_back(0);
                }
            }
            continue;
        }

        // Branch to every unvisited city v reachable from u.
        for (int v = 0; v < n; ++v) {
            if (curr.reducedMatrix[u][v] >= INF) continue;

            Node child;
            child.reducedMatrix = curr.reducedMatrix;
            long long edgeReducedCost = curr.reducedMatrix[u][v];

            // Eliminate outgoing edges from u and incoming edges to v.
            for (int k = 0; k < n; ++k) {
                child.reducedMatrix[u][k] = INF;
                child.reducedMatrix[k][v] = INF;
            }
            // Prevent premature cycle back to start city 0 before all cities are visited.
            if (curr.level + 1 < n - 1) {
                child.reducedMatrix[v][0] = INF;
            }

            long long childReduction = reduceMatrix(child.reducedMatrix);
            child.lowerBound = curr.lowerBound + edgeReducedCost + childReduction;

            if (child.lowerBound < bestCost) {
                child.path = curr.path;
                child.path.push_back(v);
                child.vertex = v;
                child.level = curr.level + 1;
                pq.push(move(child));
            } else {
                ++pruned;
            }
        }
    }

    return {bestCost, bestTour, expanded, pruned};
}

int main() {
    int n;
    cout << "Enter number of cities n: ";
    if (!(cin >> n) || n <= 0) return 0;

    vector<vector<long long>> cost(n, vector<long long>(n));
    cout << "Enter " << n << "x" << n << " cost matrix (-1 for no edge):\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long w;
            cin >> w;
            cost[i][j] = (w < 0) ? INF : w;
        }
    }

    TSPResult res = solveTSPBranchAndBound(cost);
    if (res.minCost >= INF) {
        cout << "No valid Hamiltonian tour exists.\n";
    } else {
        cout << "Minimum Tour Cost: " << res.minCost << "\n";
        cout << "Optimal Tour: ";
        for (size_t i = 0; i < res.tour.size(); ++i) {
            cout << res.tour[i] << (i + 1 == res.tour.size() ? "" : " -> ");
        }
        cout << "\nNodes expanded: " << res.expandedNodes
             << ", Nodes pruned: " << res.prunedNodes << "\n";
    }
    return 0;
}
