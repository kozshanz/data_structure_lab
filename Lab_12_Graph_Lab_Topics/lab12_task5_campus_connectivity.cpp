#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    int numBuildings;
    string* buildings;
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
        numBuildings = v;
        buildings = new string[v];
        adj = new vector<int>[v];
    }

    ~Graph() {
        delete[] buildings;
        delete[] adj;
    }

    void addBuilding(int index, string name) {
        buildings[index] = name;
    }

    void addWalkway(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool isConnected() {
        if (numBuildings == 0) return true;
        vector<bool> visited(numBuildings, false);
        BFS(0, visited);
        for (bool v : visited) {
            if (!v) return false;
        }
        return true;
    }

    void displayConnectivity() {
        cout << "--- University Building Connectivity Status ---" << endl;
        cout << "Buildings on Campus:" << endl;
        for (int i = 0; i < numBuildings; i++) {
            cout << "  - " << buildings[i] << " connects to: ";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << buildings[adj[i][j]];
                if (j < adj[i].size() - 1) cout << ", ";
            }
            if (adj[i].empty()) cout << "No walkways";
            cout << endl;
        }
        cout << "\nChecking network connectivity..." << endl;
        if (isConnected()) {
            cout << ">> STATUS: CONNECTED! Students can travel from any building to any other building." << endl;
        } else {
            cout << ">> STATUS: DISCONNECTED! Some buildings are isolated." << endl;
        }
    }
};

int main() {
    cout << "[SCENARIO A: Connected Walkway Network]" << endl;
    Graph g1(5);
    g1.addBuilding(0, "Admin Block");
    g1.addBuilding(1, "Library");
    g1.addBuilding(2, "Academic Block");
    g1.addBuilding(3, "Student Center");
    g1.addBuilding(4, "Sports Complex");

    g1.addWalkway(0, 1);
    g1.addWalkway(1, 2);
    g1.addWalkway(2, 3);
    g1.addWalkway(3, 4);
    g1.displayConnectivity();

    cout << "\n[SCENARIO B: Disconnected Walkway Network (Removing walkway to Sports Complex)]" << endl;
    Graph g2(5);
    g2.addBuilding(0, "Admin Block");
    g2.addBuilding(1, "Library");
    g2.addBuilding(2, "Academic Block");
    g2.addBuilding(3, "Student Center");
    g2.addBuilding(4, "Sports Complex");

    g2.addWalkway(0, 1);
    g2.addWalkway(1, 2);
    g2.addWalkway(2, 3);
    g2.displayConnectivity();

    return 0;
}
