#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numCities;
    string* cities;
    vector<int>* adj;

    void DFS(int u, vector<bool>& visited, vector<int>& component) {
        visited[u] = true;
        component.push_back(u);
        for (int v : adj[u]) {
            if (!visited[v]) {
                DFS(v, visited, component);
            }
        }
    }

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
        cities[index] = name;
    }

    void addRoad(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void findTransportationNetworks() {
        vector<bool> visited(numCities, false);
        int networkCount = 0;
        cout << "--- City Transportation Networks (Connected Components) ---" << endl;

        for (int i = 0; i < numCities; i++) {
            if (!visited[i]) {
                networkCount++;
                vector<int> component;
                DFS(i, visited, component);
                cout << "Network " << networkCount << ": [";
                for (size_t j = 0; j < component.size(); j++) {
                    cout << cities[component[j]];
                    if (j < component.size() - 1) cout << ", ";
                }
                cout << "]" << endl;
            }
        }
        cout << "\nTotal Number of Separate Transportation Networks: " << networkCount << endl;
    }
};

int main() {
    Graph g(7);
    g.addCity(0, "Islamabad");
    g.addCity(1, "Rawalpindi");
    g.addCity(2, "Peshawar");
    g.addCity(3, "Lahore");
    g.addCity(4, "Faisalabad");
    g.addCity(5, "Karachi");
    g.addCity(6, "Hyderabad");

    g.addRoad(0, 1);
    g.addRoad(0, 2);

    g.addRoad(3, 4);

    g.addRoad(5, 6);

    g.findTransportationNetworks();
    return 0;
}
