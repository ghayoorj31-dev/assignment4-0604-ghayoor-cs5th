
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <climits>
using namespace std;

const int V = 7;
const double INF = 1e9;

// Custom Binary Min-Heap
struct HeapNode {
    int vertex;
    double distance;
};

class BinaryMinHeap {
private:
    vector<HeapNode> heap;

    void swapNodes(int a, int b) {
        HeapNode temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[parent].distance <= heap[index].distance)
                break;

            swapNodes(parent, index);
            index = parent;
        }
    }

    void heapifyDown(int index) {
        int size = heap.size();

        while (true) {
            int smallest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < size &&
                heap[left].distance < heap[smallest].distance)
                smallest = left;

            if (right < size &&
                heap[right].distance < heap[smallest].distance)
                smallest = right;

            if (smallest == index)
                break;

            swapNodes(index, smallest);
            index = smallest;
        }
    }

public:
    bool empty() {
        return heap.empty();
    }

    void push(int vertex, double distance) {
        HeapNode newNode;
        newNode.vertex = vertex;
        newNode.distance = distance;

        heap.push_back(newNode);
        heapifyUp(heap.size() - 1);
    }

    HeapNode pop() {
        HeapNode minimum = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty())
            heapifyDown(0);

        return minimum;
    }
};

// Graph edge
struct Edge {
    int destination;
    double weight;
};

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

// Adjacency list
vector<Edge> adj[V];

// Add undirected road
void addEdge(int u, int v, double weight) {
    adj[u].push_back({v, weight});
    adj[v].push_back({u, weight});
}

// Dijkstra's algorithm
void dijkstra(int start, int destination) {
    vector<double> distance(V, INF);
    vector<int> parent(V, -1);

    BinaryMinHeap minHeap;

    distance[start] = 0;
    minHeap.push(start, 0);

    while (!minHeap.empty()) {
        HeapNode current = minHeap.pop();

        int u = current.vertex;
        double currentDistance = current.distance;

        // Ignore outdated heap entries
        if (currentDistance > distance[u])
            continue;

        // Check all neighboring vertices
        for (int i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].destination;
            double weight = adj[u][i].weight;

            if (distance[u] + weight < distance[v]) {
                distance[v] = distance[u] + weight;
                parent[v] = u;

                minHeap.push(v, distance[v]);
            }
        }
    }

    cout << "\n========== SHORTEST DISTANCES ==========\n";

    for (int i = 0; i < V; i++) {
        cout << locations[i] << " : ";

        if (distance[i] == INF)
            cout << "Unreachable\n";
        else
            cout << distance[i] << " km\n";
    }

    cout << "\n========== SHORTEST PATH ==========\n";

    if (distance[destination] == INF) {
        cout << "No path exists between the selected locations.\n";
        return;
    }

    vector<int> path;
    int current = destination;

    while (current != -1) {
        path.push_back(current);
        current = parent[current];
    }

    cout << "Starting Location: " << locations[start] << endl;
    cout << "Destination: " << locations[destination] << endl;

    cout << "\nRoute: ";

    for (int i = path.size() - 1; i >= 0; i--) {
        cout << locations[path[i]];

        if (i > 0)
            cout << " -> ";
    }

    cout << "\n\nMinimum Distance: "
         << distance[destination] << " km\n";
}

int main() {
    cout << "==========================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                ASSIGNMENT 4\n";
    cout << "==========================================\n";

    cout << "\n========== GRAPH VERTICES ==========\n";

    for (int i = 0; i < V; i++) {
        cout << "Vertex " << i << ": " << locations[i] << endl;
    }

    // Same ten assumed road distances used in Graph Traversal
    addEdge(0, 1, 12.0);
    addEdge(0, 2, 13.0);
    addEdge(0, 4, 12.5);
    addEdge(1, 2, 2.5);
    addEdge(1, 3, 4.0);
    addEdge(1, 5, 3.0);
    addEdge(2, 4, 2.0);
    addEdge(2, 6, 3.5);
    addEdge(3, 4, 2.5);
    addEdge(5, 6, 2.0);

    int start = 46 % 7;
    int destination = (46 + 3) % 7;

    cout << "\n========== DIJKSTRA SETTINGS ==========\n";
    cout << "Starting Vertex: " << start
         << " (" << locations[start] << ")\n";

    cout << "Destination Vertex: " << destination
         << " (" << locations[destination] << ")\n";

    cout << "\nUsing Custom Binary Min-Heap\n";

    dijkstra(start, destination);

    cout << "\n==========================================\n";
    cout << "       DIJKSTRA COMPLETED\n";
    cout << "==========================================\n";

    return 0;
}
