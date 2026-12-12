#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Graph {
private:
    int numVertices;
    string* labels;
    int** matrix;

public:
    Graph(int v) {
        numVertices = v;
        labels = new string[v];
        matrix = new int*[v];
        for (int i = 0; i < v; i++) {
            matrix[i] = new int[v]();
        }
    }

    ~Graph() {
        delete[] labels;
        for (int i = 0; i < numVertices; i++) {
            delete[] matrix[i];
        }
        delete[] matrix;
    }

    void setLabel(int index, string name) {
        if (index >= 0 && index < numVertices) {
            labels[index] = name;
        }
    }

    void addConnection(int u, int v) {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            matrix[u][v] = 1;
            matrix[v][u] = 1;
        }
    }

    void displayMatrix() {
        cout << "--- Computer Network Adjacency Matrix (4x4) ---" << endl << endl;
        cout << setw(12) << " ";
        for (int i = 0; i < numVertices; i++) {
            cout << setw(10) << labels[i];
        }
        cout << endl;
        cout << "  " << string(52, '-') << endl;
        for (int i = 0; i < numVertices; i++) {
            cout << setw(10) << labels[i] << " |";
            for (int j = 0; j < numVertices; j++) {
                cout << setw(10) << matrix[i][j];
            }
            cout << endl;
        }
    }
};

int main() {
    Graph net(4);
    net.setLabel(0, "PC_01");
    net.setLabel(1, "PC_02");
    net.setLabel(2, "PC_03");
    net.setLabel(3, "PC_04");

    net.addConnection(0, 1);
    net.addConnection(0, 2);
    net.addConnection(1, 3);
    net.addConnection(2, 3);

    net.displayMatrix();
    return 0;
}
