#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class CourseRegistration {
public:
    int regID;
    string studentName;
    string courseCode;
    bool isOccupied;

    CourseRegistration() {
        regID = -1;
        studentName = "";
        courseCode = "";
        isOccupied = false;
    }

    CourseRegistration(int id, string name, string code) {
        regID = id;
        studentName = name;
        courseCode = code;
        isOccupied = true;
    }
};

class CourseHashTable {
private:
    static const int TABLE_SIZE = 10;
    CourseRegistration table[TABLE_SIZE];

    int hashFunction(int regID) {
        return regID % TABLE_SIZE;
    }

public:
    void insertRegistration(int id, string name, string code) {
        int index = hashFunction(id);
        int probes = 0;

        cout << "Inserting Reg ID " << id << " (" << name << ", " << code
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

        table[index] = CourseRegistration(id, name, code);
        if (probes > 0) {
            cout << " -> Placed at Index " << index << " (Linear Probing)" << endl;
        } else {
            cout << " -> Placed at Index " << index << endl;
        }
    }

    void displayTable() {
        cout << "\n================================================================" << endl;
        cout << "         UNIVERSITY COURSE REGISTRATION HASH TABLE" << endl;
        cout << "================================================================" << endl;
        cout << left << setw(8) << "Index"
             << setw(18) << "Registration ID"
             << setw(18) << "Student Name"
             << setw(16) << "Course Code" << endl;
        cout << "----------------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].isOccupied) {
                cout << left << setw(8) << i
                     << setw(18) << table[i].regID
                     << setw(18) << table[i].studentName
                     << setw(16) << table[i].courseCode << endl;
            } else {
                cout << left << setw(8) << i
                     << setw(18) << "[Empty]"
                     << setw(18) << "-"
                     << setw(16) << "-" << endl;
            }
        }
        cout << "================================================================" << endl;
    }
};

int main() {
    CourseHashTable regSystem;

    cout << "--- Task 3: University Course Registration System ---\n" << endl;
    regSystem.insertRegistration(401, "Usman", "CS101");
    regSystem.insertRegistration(411, "Fatima", "AI201");
    regSystem.insertRegistration(421, "Hamza", "SE301");
    regSystem.insertRegistration(406, "Zain", "CS102");
    regSystem.insertRegistration(416, "Maryam", "AI202");
    regSystem.insertRegistration(426, "Hassan", "SE302");
    regSystem.insertRegistration(408, "Ayesha", "CS103");

    regSystem.displayTable();
    return 0;
}
