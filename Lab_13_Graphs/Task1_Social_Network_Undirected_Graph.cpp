#include <iostream>
#include <string>
using namespace std;

class Graph {
private:
    // Store four users (Vertices)
    string users[4] = {
        "Ali", "Ahmed", "Sara", "Bilal"
    };

    // Store friendships (Edges)
    int edges[3][2];
    int edgeCount = 0;

public:
    // Function to add friendship
    void addConnection(int user1, int user2) {
        edges[edgeCount][0] = user1;
        edges[edgeCount][1] = user2;
        edgeCount++;
    }

    // Function to display users and friendships
    void displayGraph() {
        cout << "All Users:" << endl;
        for (int i = 0; i < 4; i++) {
            cout << users[i] << endl;
        }

        cout << "\nUser Friendships:" << endl;
        for (int i = 0; i < edgeCount; i++) {
            cout << users[edges[i][0]]
                 << " -- "
                 << users[edges[i][1]]
                 << endl;
        }
    }
};

int main() {
    // Create Graph object
    Graph g;

    // Add friendships
    g.addConnection(0, 1);  // Ali - Ahmed
    g.addConnection(0, 2);  // Ali - Sara
    g.addConnection(1, 3);  // Ahmed - Bilal

    // Display graph
    g.displayGraph();

    return 0;
}
