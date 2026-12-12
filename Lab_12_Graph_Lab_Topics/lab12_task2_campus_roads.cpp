#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numBuildings;
    string* buildings;
    vector<int>* adj;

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
        if (index >= 0 && index < numBuildings) {
            buildings[index] = name;
        }
    }

    void addRoad(int u, int v) {
        if (u >= 0 && u < numBuildings && v >= 0 && v < numBuildings) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    void displayRoads() {
        cout << "--- University Campus Road Network ---" << endl;
        for (int i = 0; i < numBuildings; i++) {
            cout << "Building: " << buildings[i] << endl;
            cout << "  Connected to: ";
            if (adj[i].empty()) {
                cout << "None" << endl;
            } else {
                for (size_t j = 0; j < adj[i].size(); j++) {
                    cout << buildings[adj[i][j]];
                    if (j < adj[i].size() - 1) cout << ", ";
                }
                cout << endl;
            }
        }
    }
};

int main() {
    Graph campus(5);
    campus.addBuilding(0, "Academic Block");
    campus.addBuilding(1, "Library");
    campus.addBuilding(2, "Admin Block");
    campus.addBuilding(3, "Cafeteria");
    campus.addBuilding(4, "Sports Complex");

    campus.addRoad(0, 1);
    campus.addRoad(0, 2);
    campus.addRoad(1, 3);
    campus.addRoad(2, 3);
    campus.addRoad(3, 4);

    campus.displayRoads();
    return 0;
}
