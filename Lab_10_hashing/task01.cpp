#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class HospitalHashTable {
private:
    static const int TABLE_SIZE = 10;
    int patientID[TABLE_SIZE];
    string patientName[TABLE_SIZE];
    string disease[TABLE_SIZE];
    bool isOccupied[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

public:
    HospitalHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            patientID[i] = -1;
            patientName[i] = "";
            disease[i] = "";
            isOccupied[i] = false;
        }
    }

    void insertPatient(int id, string name, string dis) {
        int index = hashFunction(id);
        int probes = 0;

        cout << "Inserting Patient ID " << id << " (" << name << ", " << dis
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

        patientID[index] = id;
        patientName[index] = name;
        disease[index] = dis;
        isOccupied[index] = true;

        if (probes > 0) {
            cout << " -> Placed at Index " << index << " (Linear Probing)" << endl;
        } else {
            cout << " -> Placed at Index " << index << endl;
        }
    }

    void displayTable() {
        cout << "\n============================================================" << endl;
        cout << "        HOSPITAL PATIENT REGISTRATION HASH TABLE" << endl;
        cout << "============================================================" << endl;
        cout << left << setw(8) << "Index"
             << setw(14) << "Patient ID"
             << setw(18) << "Patient Name"
             << setw(18) << "Disease" << endl;
        cout << "------------------------------------------------------------" << endl;

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (isOccupied[i]) {
                cout << left << setw(8) << i
                     << setw(14) << patientID[i]
                     << setw(18) << patientName[i]
                     << setw(18) << disease[i] << endl;
            } else {
                cout << left << setw(8) << i
                     << setw(14) << "[Empty]"
                     << setw(18) << "-"
                     << setw(18) << "-" << endl;
            }
        }
        cout << "============================================================" << endl;
    }
};

int main() {
    HospitalHashTable hospital;

    cout << "--- Task 1: Hospital Patient Registration System ---\n" << endl;
    hospital.insertPatient(201, "Ahmed", "Fever");
    hospital.insertPatient(211, "Sara", "Flu");
    hospital.insertPatient(221, "Ali", "Diabetes");
    hospital.insertPatient(205, "Hassan", "Allergy");
    hospital.insertPatient(215, "Ayesha", "Asthma");
    hospital.insertPatient(208, "Bilal", "Fever");

    hospital.displayTable();
    return 0;
}
