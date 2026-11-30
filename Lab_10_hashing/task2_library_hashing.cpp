#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Book {
public:
    int bookID;
    string bookTitle;
    string authorName;
    bool isOccupied;

    Book() {
        bookID = -1;
        bookTitle = "";
        authorName = "";
        isOccupied = false;
    }

    Book(int id, string title, string author) {
        bookID = id;
        bookTitle = title;
        authorName = author;
        isOccupied = true;
    }
};

class LibraryHashTable {
private:
    static const int TABLE_SIZE = 10;
    Book table[TABLE_SIZE];

    int hashFunction(int bookID) {
        return bookID % TABLE_SIZE;
    }

public:
    void insertBook(int id, string title, string author) {
        int index = hashFunction(id);
        int probes = 0;

        cout << "Inserting Book ID " << id << " (" << title << ") -> Hash("
             << id << ") = " << id << " % " << TABLE_SIZE << " = " << index;

        while (table[index].isOccupied) {
            cout << " [Collision at " << index << "]";
            index = (index + 1) % TABLE_SIZE;
            probes++;
            if (probes == TABLE_SIZE) {
                cout << " -> Hash Table is full! Cannot insert." << endl;
                return;
            }
        }

        table[index] = Book(id, title, author);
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
            if (table[i].isOccupied) {
                cout << left << setw(8) << i
                     << setw(11) << table[i].bookID
                     << setw(28) << table[i].bookTitle
                     << setw(20) << table[i].authorName << endl;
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
