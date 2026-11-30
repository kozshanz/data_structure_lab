#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Order {
public:
    int orderID;
    string customerName;
    string productName;
    bool isOccupied;

    Order() {
        orderID = -1;
        customerName = "";
        productName = "";
        isOccupied = false;
    }

    Order(int id, string customer, string product) {
        orderID = id;
        customerName = customer;
        productName = product;
        isOccupied = true;
    }
};

class OrderHashTable {
private:
    static const int TABLE_SIZE = 10;
    Order table[TABLE_SIZE];

    int hashFunction(int orderID) {
        return orderID % TABLE_SIZE;
    }

public:
    void insertOrder(int id, string customer, string product) {
        int index = hashFunction(id);
        int probes = 0;

        cout << "Inserting Order ID " << id << " (" << customer << ", " << product
             << ") -> Hash(" << id << ") = " << id << " % " << TABLE_SIZE << " = " << index;

        while (table[index].isOccupied) {
            cout << " [Collision at " << index << "]";
            index = (index + 1) % TABLE_SIZE;
            probes++;
            if (probes == TABLE_SIZE) {
                cout << " -> Hash Table is full! Cannot insert." << endl;
                return;
            }
        }

        table[index] = Order(id, customer, product);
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
            if (table[i].isOccupied) {
                cout << left << setw(8) << i
                     << setw(14) << table[i].orderID
                     << setw(18) << table[i].customerName
                     << setw(18) << table[i].productName << endl;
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
