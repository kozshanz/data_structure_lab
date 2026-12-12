#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numVertices;
    string* users;
    vector<int>* adj;

public:
    Graph(int v) {
        numVertices = v;
        users = new string[v];
        adj = new vector<int>[v];
    }

    ~Graph() {
        delete[] users;
        delete[] adj;
    }

    void addUser(int index, string name) {
        if (index >= 0 && index < numVertices) {
            users[index] = name;
        }
    }

    void addFriendship(int u, int v) {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    void displayNetwork() {
        cout << "--- Social Media Friendship Network ---" << endl;
        for (int i = 0; i < numVertices; i++) {
            cout << "User: " << users[i] << " -> Friends: [";
            for (size_t j = 0; j < adj[i].size(); j++) {
                cout << users[adj[i][j]];
                if (j < adj[i].size() - 1) cout << ", ";
            }
            cout << "]" << endl;
        }
    }
};

int main() {
    Graph g(5);
    g.addUser(0, "Ahmed");
    g.addUser(1, "Sara");
    g.addUser(2, "Ali");
    g.addUser(3, "Hassan");
    g.addUser(4, "Bilal");

    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 3);
    g.addFriendship(2, 4);
    g.addFriendship(3, 4);

    g.displayNetwork();
    return 0;
}
