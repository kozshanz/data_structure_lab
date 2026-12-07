#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class LibraryHashTable {
private:
    static const int TABLE_SIZE = 10;
    int bookID[TABLE_SIZE];
    string bookTitle[TABLE_SIZE];
    string authorName[TABLE_SIZE];
    bool isOccupied[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

public:
    LibraryHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            bookID[i] = -1;
            bookTitle[i] = "";
            authorName[i] = "";
            isOccupied[i] = false;
        }
    }

    void insertBook(int id, string title, string author) {
        int index = hashFunction(id);
        int probes = 0;

        cout << "Inserting Book ID " << id << " (" << title << ") -> Hash("
             << id << ") = " << id << " % " << TABLE_SIZE << " = " << index;

        while (isOccupied[index]) {
            cout << " [Collision at " << index << "]";
            index = (index + 1) % TABLE_SIZE;
            probes++;
            if (probes == TABLE_SIZE) {
                cout << " -> Hash Table is full! Cannot insert." << endl;
                return;
            }
        }

        bookID[index] = id;
        bookTitle[index] = title;
        authorName[index] = author;
        isOccupied[index] = true;

        if (probes > 0) {
            cout << " -> Placed at Index " << index << " (Linear Probing)" << endl;
        } else {
            cout << " -> Placed at Index " << index << endl;
        }
    }

    void displayTable() {
        cout << "\n======================================================================" << endl;
        cout << "              LIBRARY BOOK MANAGEMENT HASH TABLE" << endl;
        cout << "======================================================================" << endl;
        cout << left << setw(8) << "Index"
             << setw(11) << "Book ID"
             << setw(28) << "Book Title"
             << setw(20) << "Author Name" << endl;
        cout << "----------------------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (isOccupied[i]) {
                cout << left << setw(8) << i
                     << setw(11) << bookID[i]
                     << setw(28) << bookTitle[i]
                     << setw(20) << authorName[i] << endl;
            } else {
                cout << left << setw(8) << i
                     << setw(11) << "[Empty]"
                     << setw(28) << "-"
                     << setw(20) << "-" << endl;
            }
        }
        cout << "======================================================================" << endl;
    }
};

int main() {
    LibraryHashTable library;

    cout << "--- Task 2: Library Book Management System ---\n" << endl;
    library.insertBook(301, "Data Structures", "Mark Allen");
    library.insertBook(311, "C++ Programming", "Bjarne");
    library.insertBook(321, "Database Systems", "Elmasri");
    library.insertBook(305, "Computer Networks", "Tanenbaum");
    library.insertBook(315, "Operating Systems", "Galvin");
    library.insertBook(308, "Artificial Intelligence", "Russell");

    library.displayTable();
    return 0;
}
