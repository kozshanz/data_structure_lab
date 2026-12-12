#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numBuildings;
    string* buildings;
    vector<int>* adj;

    void DFSUtil(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << "-> " << buildings[u] << " ";
        for (int v : adj[u]) {
            if (!visited[v]) {
                DFSUtil(v, visited);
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

    void addRoad(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void DFS(int startIdx) {
        if (startIdx < 0 || startIdx >= numBuildings) {
            cout << "Invalid starting building!" << endl;
            return;
        }
        vector<bool> visited(numBuildings, false);
        cout << "Depth First Search (DFS) starting from [" << buildings[startIdx] << "]:" << endl;
        DFSUtil(startIdx, visited);
        cout << endl;
    }
};

int main() {
    Graph campus(7);
    campus.addBuilding(0, "Admin Block");
    campus.addBuilding(1, "Library");
    campus.addBuilding(2, "Academic Block");
    campus.addBuilding(3, "Cafeteria");
    campus.addBuilding(4, "Auditorium");
    campus.addBuilding(5, "Hostel");
    campus.addBuilding(6, "Gym");

    campus.addRoad(0, 1);
    campus.addRoad(0, 2);
    campus.addRoad(1, 3);
    campus.addRoad(2, 4);
    campus.addRoad(3, 5);
    campus.addRoad(4, 6);

    campus.DFS(0);
    return 0;
}
