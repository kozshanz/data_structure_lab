#include <iostream>
#include <string>
#include <vector>
using namespace std;

class ComputerNetwork {
private:
    int numComputers;
    string* computers;
    vector<int>* adj;

    void DFSUtil(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << computers[u] << " ";
        for (int v : adj[u]) {
            if (!visited[v]) {
                DFSUtil(v, visited);
            }
        }
    }

public:
    ComputerNetwork(int v) {
        numComputers = v;
        computers = new string[v];
        adj = new vector<int>[v];
    }

    ~ComputerNetwork() {
        delete[] computers;
        delete[] adj;
    }

    void addComputer(int index, string name) {
        computers[index] = name;
    }

    void addConnection(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void exploreNetworkDFS(int start) {
        vector<bool> visited(numComputers, false);
        cout << "--- Computer Network DFS Exploration ---" << endl;
        cout << "Starting from " << computers[start] << ":" << endl;
        cout << "Traversal Order: ";
        DFSUtil(start, visited);
        cout << endl;
    }
};

int main() {
    ComputerNetwork net(6);
    net.addComputer(0, "PC_01");
    net.addComputer(1, "PC_02");
    net.addComputer(2, "PC_03");
    net.addComputer(3, "PC_04");
    net.addComputer(4, "PC_05");
    net.addComputer(5, "PC_06");

    net.addConnection(0, 1);
    net.addConnection(0, 2);
    net.addConnection(1, 3);
    net.addConnection(2, 4);
    net.addConnection(3, 5);
    net.addConnection(4, 5);

    net.exploreNetworkDFS(0);
    return 0;
}
