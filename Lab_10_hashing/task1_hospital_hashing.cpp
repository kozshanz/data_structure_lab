#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Patient {
public:
    int patientID;
    string patientName;
    string disease;
    bool isOccupied;

    Patient() {
        patientID = -1;
        patientName = "";
        disease = "";
        isOccupied = false;
    }

    Patient(int id, string name, string dis) {
        patientID = id;
        patientName = name;
        disease = dis;
        isOccupied = true;
    }
};

class HospitalHashTable {
private:
    static const int TABLE_SIZE = 10;
    Patient table[TABLE_SIZE];

    int hashFunction(int patientID) {
        return patientID % TABLE_SIZE;
    }

public:
    void insertPatient(int id, string name, string disease) {
        int index = hashFunction(id);
        int originalIndex = index;
        int probes = 0;

        cout << "Inserting Patient ID " << id << " (" << name << ", " << disease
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

        table[index] = Patient(id, name, disease);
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
            if (table[i].isOccupied) {
                cout << left << setw(8) << i
                     << setw(14) << table[i].patientID
                     << setw(18) << table[i].patientName
                     << setw(18) << table[i].disease << endl;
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
