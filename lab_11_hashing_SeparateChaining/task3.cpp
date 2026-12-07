#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class CourseHashTable {
private:
    static const int TABLE_SIZE = 10;
    int regID[TABLE_SIZE];
    string studentName[TABLE_SIZE];
    string courseCode[TABLE_SIZE];
    bool isOccupied[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

public:
    CourseHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            regID[i] = -1;
            studentName[i] = "";
            courseCode[i] = "";
            isOccupied[i] = false;
        }
    }

    void insertRegistration(int id, string name, string code) {
        int index = hashFunction(id);
        int probes = 0;

        cout << "Inserting Reg ID " << id << " (" << name << ", " << code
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

        regID[index] = id;
        studentName[index] = name;
        courseCode[index] = code;
        isOccupied[index] = true;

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
            if (isOccupied[i]) {
                cout << left << setw(8) << i
                     << setw(18) << regID[i]
                     << setw(18) << studentName[i]
                     << setw(16) << courseCode[i] << endl;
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
