#include <iostream>
#include <vector>
using namespace std;

class Graph {
private:
    vector<int> adj[6];
    bool visited[6] = {};

    // Recursive DFS function
    void DFS(int vertex) {
        visited[vertex] = true;
        cout << vertex << " ";

        for (int next : adj[vertex]) {
            if (!visited[next]) {
                DFS(next);
            }
        }
    }

public:
    // Function to add edges
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Function to start DFS
    void startDFS(int start) {
        DFS(start);
    }
};

int main() {
    Graph g;

    // Adding graph connections
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);

    cout << "DFS Traversal: ";

    // Start traversal from vertex 0
    g.startDFS(0);

    return 0;
}
