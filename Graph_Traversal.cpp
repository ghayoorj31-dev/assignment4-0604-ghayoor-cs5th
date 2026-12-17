
#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <string>
#include <ctime>
using namespace std;

const int V = 7;
const int RR = 46;

string locations[V] = {
    "Home of MuhammadGhayoor",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Harkishan Garh Fort",
    "Zafar Park",
    "Italian Mall",
    "Citi Shopper Super Mall"
};

struct Edge {
    int source;
    int destination;
    double distance;
};

class Graph {
private:
    vector<pair<int, double> > adj[V];

    void DFSUtil(int vertex, bool visited[]) {
        visited[vertex] = true;

        cout << vertex << " (" << locations[vertex] << ")" << endl;

        for (int i = 0; i < adj[vertex].size(); i++) {
            int neighbour = adj[vertex][i].first;

            if (!visited[neighbour]) {
                DFSUtil(neighbour, visited);
            }
        }
    }

public:
    void addEdge(int u, int v, double distance) {
        adj[u].push_back(make_pair(v, distance));
        adj[v].push_back(make_pair(u, distance));
    }

    void displayAdjacencyList() {
        cout << "\n========== ADJACENCY LIST ==========" << endl;

        for (int i = 0; i < V; i++) {
            cout << "\nVertex " << i << " (" << locations[i] << ")";

            for (int j = 0; j < adj[i].size(); j++) {
                cout << "\n  -> Vertex "
                     << adj[i][j].first
                     << " (" << locations[adj[i][j].first] << ")"
                     << " | Distance: "
                     << adj[i][j].second << " km";
            }

            cout << endl;
        }
    }

    void BFS(int start) {
        bool visited[V] = {false};
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\n========== BREADTH FIRST SEARCH =========="
             << endl;

        cout << "Starting Vertex: " << start << endl;

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            cout << current << " (" << locations[current]
                 << ")" << endl;

            for (int i = 0; i < adj[current].size(); i++) {
                int neighbour = adj[current][i].first;

                if (!visited[neighbour]) {
                    visited[neighbour] = true;
                    q.push(neighbour);
                }
            }
        }
    }

    void DFS(int start) {
        bool visited[V] = {false};

        cout << "\n========== DEPTH FIRST SEARCH =========="
             << endl;

        cout << "Starting Vertex: " << start << endl;

        DFSUtil(start, visited);
    }
};

int main() {
    time_t now = time(0);
    tm* localTime = localtime(&now);

    cout << "==========================================" << endl;
    cout << "       DATA STRUCTURES AND ALGORITHMS" << endl;
    cout << "                ASSIGNMENT 4" << endl;
    cout << "==========================================" << endl;

    cout << "Student Name : Muhammad Ghayoor" << endl;
    cout << "Roll Number  : F24-00604" << endl;
    cout << "Section      : c" << endl;

    cout << "Date         : "
         << put_time(localTime, "%d-%m-%Y") << endl;

    cout << "Time         : "
         << put_time(localTime, "%H:%M:%S") << endl;

    cout << "==========================================" << endl;

    cout << "\n========== GRAPH VERTICES ==========" << endl;

    for (int i = 0; i < V; i++) {
        cout << "Vertex " << i << ": "
             << locations[i] << endl;
    }

    // Ten undirected road connections
    Edge roads[10] = {
        {0, 1, 0},
        {0, 2, 0},
        {0, 4, 0},
        {1, 2, 0},
        {1, 3, 0},
        {1, 5, 0},
        {2, 4, 0},
        {2, 6, 0},
        {3, 4, 0},
        {5, 6, 0}
    };

    cout << "\n========== ROAD DISTANCES ==========" << endl;
    cout << "Enter the Google Maps road distances in km." << endl;

    for (int i = 0; i < 10; i++) {
        cout << "\nRoad " << i + 1 << ": "
             << locations[roads[i].source]
             << " to "
             << locations[roads[i].destination]
             << endl;

        cout << "Distance (km): ";
        cin >> roads[i].distance;

        while (cin.fail() || roads[i].distance <= 0) {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Please enter a valid positive distance: ";
            cin >> roads[i].distance;
        }
    }

    Graph graph;

    for (int i = 0; i < 10; i++) {
        graph.addEdge(
            roads[i].source,
            roads[i].destination,
            roads[i].distance
        );
    }

    graph.displayAdjacencyList();

    // Required vertices for roll number F24-0946
    int startVertex = RR % 7;
    int destinationVertex = (RR + 3) % 7;

    cout << "\n========== GRAPH SEARCH SETTINGS =========="
         << endl;

    cout << "Starting Vertex: " << startVertex
         << " (" << locations[startVertex] << ")" << endl;

    cout << "Destination Vertex: " << destinationVertex
         << " (" << locations[destinationVertex] << ")" << endl;

    graph.BFS(startVertex);
    graph.DFS(startVertex);

    cout << "\n==========================================" << endl;
    cout << "       GRAPH TRAVERSAL COMPLETED" << endl;
    cout << "==========================================" << endl;

    return 0;
}
