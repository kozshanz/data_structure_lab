#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
private:
    int numUsers;
    string* users;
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
        numUsers = v;
        users = new string[v];
        adj = new vector<int>[v];
    }

    ~Graph() {
        delete[] users;
        delete[] adj;
    }

    void addUser(int index, string name) {
        users[index] = name;
    }

    void addFriendship(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void findSocialGroups() {
        vector<bool> visited(numUsers, false);
        int groupCount = 0;
        cout << "--- Social Media Friendship Groups (Connected Components) ---" << endl;
        
        for (int i = 0; i < numUsers; i++) {
            if (!visited[i]) {
                groupCount++;
                vector<int> component;
                DFS(i, visited, component);
                cout << "Group " << groupCount << ": { ";
                for (size_t j = 0; j < component.size(); j++) {
                    cout << users[component[j]];
                    if (j < component.size() - 1) cout << ", ";
                }
                cout << " }" << endl;
            }
        }
        cout << "\nTotal Number of Separate Social Groups: " << groupCount << endl;
    }
};

int main() {
    Graph g(8);
    g.addUser(0, "Ahmed");
    g.addUser(1, "Sara");
    g.addUser(2, "Ali");
    g.addUser(3, "Hassan");
    g.addUser(4, "Bilal");
    g.addUser(5, "Fatima");
    g.addUser(6, "Usman");
    g.addUser(7, "Zain");

    g.addFriendship(0, 1);
    g.addFriendship(0, 2);

    g.addFriendship(3, 4);
    g.addFriendship(4, 5);

    g.addFriendship(6, 7);

    g.findSocialGroups();
    return 0;
}
