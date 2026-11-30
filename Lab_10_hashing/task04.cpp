#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class OrderHashTable {
private:
    static const int TABLE_SIZE = 10;
    int orderID[TABLE_SIZE];
    string customerName[TABLE_SIZE];
    string productName[TABLE_SIZE];
    bool isOccupied[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

public:
    OrderHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            orderID[i] = -1;
            customerName[i] = "";
            productName[i] = "";
            isOccupied[i] = false;
        }
    }

    void insertOrder(int id, string customer, string product) {
        int index = hashFunction(id);
        int probes = 0;

        cout << "Inserting Order ID " << id << " (" << customer << ", " << product
             << ") -> Hash(" << id << ") = " << id << " % " << TABLE_SIZE << " = " << index;

        while (isOccupied[index]) {
            cout << " [Collision at " << index << "]";
            index = (index + 1) % TABLE_SIZE;
            probes++;
            if (probes == TABLE_SIZE) {
                cout << " -> Hash Table is full! Cannot insert." << endl;
                return;
            }
        }

        orderID[index] = id;
        customerName[index] = customer;
        productName[index] = product;
        isOccupied[index] = true;

        if (probes > 0) {
            cout << " -> Placed at Index " << index << " (Linear Probing)" << endl;
        } else {
            cout << " -> Placed at Index " << index << endl;
        }
    }

    void displayTable() {
        cout << "\n================================================================" << endl;
        cout << "         ONLINE SHOPPING ORDER MANAGEMENT HASH TABLE" << endl;
        cout << "================================================================" << endl;
        cout << left << setw(8) << "Index"
             << setw(14) << "Order ID"
             << setw(18) << "Customer Name"
             << setw(18) << "Product Name" << endl;
        cout << "----------------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (isOccupied[i]) {
                cout << left << setw(8) << i
                     << setw(14) << orderID[i]
                     << setw(18) << customerName[i]
                     << setw(18) << productName[i] << endl;
            } else {
                cout << left << setw(8) << i
                     << setw(14) << "[Empty]"
                     << setw(18) << "-"
                     << setw(18) << "-" << endl;
            }
        }
        cout << "================================================================" << endl;
    }
};

int main() {
    OrderHashTable orders;

    cout << "--- Task 4: Online Shopping Order Management System ---\n" << endl;
    orders.insertOrder(501, "Ali", "Laptop");
    orders.insertOrder(511, "Ahmed", "Mobile");
    orders.insertOrder(521, "Sara", "Headphones");
    orders.insertOrder(506, "Bilal", "Keyboard");
    orders.insertOrder(516, "Ayesha", "Mouse");
    orders.insertOrder(526, "Hassan", "Monitor");
    orders.insertOrder(508, "Fatima", "Printer");
    orders.insertOrder(518, "Usman", "Tablet");

    orders.displayTable();
    return 0;
}
