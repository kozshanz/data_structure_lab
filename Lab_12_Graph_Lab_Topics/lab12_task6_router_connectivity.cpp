#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    int numRouters;
    string* routers;
    vector<int>* adj;

    void BFS(int start, vector<bool>& visited) {
        queue<int> q;
        q.push(start);
        visited[start] = true;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }

public:
    Graph(int v) {
        numRouters = v;
        routers = new string[v];
        adj = new vector<int>[v];
    }

    ~Graph() {
        delete[] routers;
        delete[] adj;
    }

    void addRouter(int index, string name) {
        routers[index] = name;
    }

    void addLink(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool allReachable() {
        if (numRouters == 0) return true;
        vector<bool> visited(numRouters, false);
        BFS(0, visited);
        for (bool v : visited) {
            if (!v) return false;
        }
        return true;
    }

    void displayStatus() {
        cout << "--- ISP Router Network Connectivity ---" << endl;
        for (int i = 0; i < numRouters; i++) {
            cout << routers[i] << " links: ";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << routers[adj[i][j]];
                if (j < adj[i].size() - 1) cout << ", ";
            }
            if (adj[i].empty()) cout << "None";
            cout << endl;
        }
        cout << "\nRunning Connectivity Check..." << endl;
        if (allReachable()) {
            cout << ">> RESULT: ALL ROUTERS ARE REACHABLE FROM ONE ANOTHER (Connected Network)" << endl;
        } else {
            cout << ">> RESULT: NETWORK DISCONNECTED! Reachability failure detected." << endl;
        }
    }
};

int main() {
    cout << "[Testing ISP Network with Full Connections]" << endl;
    Graph g(6);
    g.addRouter(0, "Router_A");
    g.addRouter(1, "Router_B");
    g.addRouter(2, "Router_C");
    g.addRouter(3, "Router_D");
    g.addRouter(4, "Router_E");
    g.addRouter(5, "Router_F");

    g.addLink(0, 1);
    g.addLink(0, 2);
    g.addLink(1, 3);
    g.addLink(2, 4);
    g.addLink(3, 5);
    g.addLink(4, 5);

    g.displayStatus();

    cout << "\n[Testing ISP Network with Isolated Router_F]" << endl;
    Graph g_isolated(6);
    g_isolated.addRouter(0, "Router_A");
    g_isolated.addRouter(1, "Router_B");
    g_isolated.addRouter(2, "Router_C");
    g_isolated.addRouter(3, "Router_D");
    g_isolated.addRouter(4, "Router_E");
    g_isolated.addRouter(5, "Router_F");

    g_isolated.addLink(0, 1);
    g_isolated.addLink(0, 2);
    g_isolated.addLink(1, 3);
    g_isolated.addLink(2, 4);
    g_isolated.addLink(3, 4);

    g_isolated.displayStatus();

    return 0;
}
