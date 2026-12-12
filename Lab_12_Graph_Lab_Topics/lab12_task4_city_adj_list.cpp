#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numCities;
    string* cities;
    vector<int>* adj;

public:
    Graph(int v) {
        numCities = v;
        cities = new string[v];
        adj = new vector<int>[v];
    }

    ~Graph() {
        delete[] cities;
        delete[] adj;
    }

    void addCity(int index, string name) {
        if (index >= 0 && index < numCities) {
            cities[index] = name;
        }
    }

    void addRoad(int u, int v) {
        if (u >= 0 && u < numCities && v >= 0 && v < numCities) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    void displayAdjacencyList() {
        cout << "--- City Road Network (Adjacency List) ---" << endl;
        for (int i = 0; i < numCities; i++) {
            cout << "[" << cities[i] << "] -> ";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << cities[adj[i][j]];
                if (j < adj[i].size() - 1) cout << " -> ";
            }
            cout << " -> NULL" << endl;
        }
    }
};

int main() {
    Graph g(5);
    g.addCity(0, "Islamabad");
    g.addCity(1, "Rawalpindi");
    g.addCity(2, "Peshawar");
    g.addCity(3, "Lahore");
    g.addCity(4, "Karachi");

    g.addRoad(0, 1);
    g.addRoad(0, 2);
    g.addRoad(1, 3);
    g.addRoad(3, 4);

    g.displayAdjacencyList();
    return 0;
}
