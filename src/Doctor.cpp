#include "Doctor.h"
#include <iostream>

Doctor::Doctor(const string& u, const string& n, int a)
    : User(u, n, a) {}

void Doctor::displayMenu() const {
    cout << "\n==== Doctor Menu ====\n"
         << "1. View Patient Records\n"
         << "2. View Profile\n"
         << "3. Logout\n"
         << "Choice: ";
}

void Doctor::saveToFile()  const {}   // Doctors have no extra data to persist
void Doctor::loadFromFile()       {}

void Doctor::viewPatientRecords(const vector<unique_ptr<Patient>>& patients) const {
    if (patients.empty()) { cout << "No patients registered.\n"; return; }

    cout << "\nSelect a patient:\n";
    for (size_t i = 0; i < patients.size(); ++i)
        cout << i + 1 << ". " << patients[i]->getName()
             << " (" << patients[i]->getUsername() << ")\n";

    cout << "Choice: ";
    int choice; cin >> choice; cin.ignore();

    if (choice < 1 || choice > static_cast<int>(patients.size())) {
        cout << "Invalid selection.\n"; return;
    }
    cout << "\nHealth records for " << patients[choice-1]->getName() << ":\n";
    patients[choice-1]->viewRecords();
}
