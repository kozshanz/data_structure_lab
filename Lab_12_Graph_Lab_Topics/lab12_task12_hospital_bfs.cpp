#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

class HospitalGraph {
private:
    int numDepts;
    string* departments;
    vector<int>* adj;

public:
    HospitalGraph(int v) {
        numDepts = v;
        departments = new string[v];
        adj = new vector<int>[v];
    }

    ~HospitalGraph() {
        delete[] departments;
        delete[] adj;
    }

    void addDepartment(int index, string name) {
        departments[index] = name;
    }

    void addPathway(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void BFSNavigation(int start) {
        vector<bool> visited(numDepts, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "--- Hospital Department Navigation (BFS Traversal) ---" << endl;
        cout << "Starting Point: " << departments[start] << endl;
        cout << "Visiting Order: " << endl;

        int step = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << "Step " << step++ << ": Visiting " << departments[u] << endl;

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }
};

int main() {
    HospitalGraph hg(7);
    hg.addDepartment(0, "Reception Area");
    hg.addDepartment(1, "Emergency");
    hg.addDepartment(2, "OPD");
    hg.addDepartment(3, "Pharmacy");
    hg.addDepartment(4, "ICU");
    hg.addDepartment(5, "Radiology");
    hg.addDepartment(6, "Cardiology");

    hg.addPathway(0, 1);
    hg.addPathway(0, 2);
    hg.addPathway(1, 3);
    hg.addPathway(1, 4);
    hg.addPathway(2, 5);
    hg.addPathway(3, 6);

    hg.BFSNavigation(0);
    return 0;
}
