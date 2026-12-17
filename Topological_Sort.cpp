
#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

const int V = 7;

// Location names
string locations[V] = {
    "Home of Muhammad Ghayoor",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Harkishan Garh Fort",
    "Zafar Park",
    "Italian Mall",
    "Citi Shopper Super Mall"
};

// Directed graph adjacency list
vector<int> adj[V];

// Add a directed edge
void addEdge(int u, int v) {
    adj[u].push_back(v);
}

// Kahn's Topological Sorting Algorithm
void topologicalSort() {
    int indegree[V] = {0};

    // Calculate indegree of every vertex
    for (int u = 0; u < V; u++) {
        for (int v : adj[u]) {
            indegree[v]++;
        }
    }

    cout << "\n========== INDEGREE OF VERTICES ==========\n";

    for (int i = 0; i < V; i++) {
        cout << "Vertex " << i << " ("
             << locations[i] << ") : "
             << indegree[i] << endl;
    }

    // Queue stores vertices with indegree zero
    queue<int> q;

    for (int i = 0; i < V; i++) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> order;

    // Process vertices using Kahn's Algorithm
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        order.push_back(u);

        for (int v : adj[u]) {
            indegree[v]--;

            if (indegree[v] == 0) {
                q.push(v);
            }
        }
    }

    cout << "\n========== TOPOLOGICAL SORTING ==========\n";

    // Check whether a cycle exists
    if (order.size() != V) {
        cout << "Cycle detected in the graph.\n";
        cout << "Topological sorting is not possible.\n";
    }
    else {
        cout << "Topological Order:\n";

        for (int i = 0; i < order.size(); i++) {
            cout << order[i] << " ("
                 << locations[order[i]] << ")";

            if (i < order.size() - 1) {
                cout << " -> ";
            }
        }

        cout << "\n\nTopological sorting completed successfully.\n";
    }
}

int main() {
    cout << "==========================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                ASSIGNMENT 4\n";
    cout << "==========================================\n";

    cout << "\n========== GRAPH VERTICES ==========\n";

    for (int i = 0; i < V; i++) {
        cout << "Vertex " << i << ": "
             << locations[i] << endl;
    }

    // Directed edges for the dependency graph
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 5);
    addEdge(2, 4);
    addEdge(2, 6);
    addEdge(3, 4);
    addEdge(5, 6);

    cout << "\n========== DIRECTED EDGES ==========\n";

    for (int u = 0; u < V; u++) {
        for (int v : adj[u]) {
            cout << locations[u] << " -> "
                 << locations[v] << endl;
        }
    }

    topologicalSort();

    cout << "\n==========================================\n";
    cout << "       TOPOLOGICAL SORT COMPLETED\n";
    cout << "==========================================\n";

    return 0;
}
