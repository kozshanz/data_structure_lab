#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

class FriendshipGraph {
private:
    int numUsers;
    string* users;
    vector<int>* adj;

public:
    FriendshipGraph(int v) {
        numUsers = v;
        users = new string[v];
        adj = new vector<int>[v];
    }

    ~FriendshipGraph() {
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

    void findFriendsLevelByLevel(int start) {
        vector<bool> visited(numUsers, false);
        vector<int> level(numUsers, 0);
        queue<int> q;

        visited[start] = true;
        level[start] = 0;
        q.push(start);

        cout << "--- BFS Friendship Exploration Level by Level ---" << endl;
        cout << "Starting User: " << users[start] << endl << endl;

        cout << "Level 0 (Self): " << users[start] << endl;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    level[v] = level[u] + 1;
                    q.push(v);
                }
            }
        }

        int maxLvl = 0;
        for (int i = 0; i < numUsers; i++) {
            if (level[i] > maxLvl) maxLvl = level[i];
        }

        for (int l = 1; l <= maxLvl; l++) {
            cout << "Level " << l << " (";
            if (l == 1) cout << "Direct Friends): ";
            else cout << "Friends of Friends): ";
            bool first = true;
            for (int i = 0; i < numUsers; i++) {
                if (visited[i] && level[i] == l) {
                    if (!first) cout << ", ";
                    cout << users[i];
                    first = false;
                }
            }
            cout << endl;
        }
    }
};

int main() {
    FriendshipGraph fg(7);
    fg.addUser(0, "Ahmed");
    fg.addUser(1, "Sara");
    fg.addUser(2, "Ali");
    fg.addUser(3, "Hassan");
    fg.addUser(4, "Bilal");
    fg.addUser(5, "Fatima");
    fg.addUser(6, "Zain");

    fg.addFriendship(0, 1);
    fg.addFriendship(0, 2);
    fg.addFriendship(1, 3);
    fg.addFriendship(1, 4);
    fg.addFriendship(2, 5);
    fg.addFriendship(3, 6);

    fg.findFriendsLevelByLevel(0);
    return 0;
}
