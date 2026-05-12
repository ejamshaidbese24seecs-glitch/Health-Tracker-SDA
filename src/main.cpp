#include <iostream>
#include <limits>
#include "AppFacade.h"
using namespace std;

// ─────────────────────────────────────────────────────────────
// main.cpp — entry point only.
// All business logic is hidden behind AppFacade.
// This file has zero direct dependency on UserManager,
// DoctorBot, Patient, or Doctor — pure Facade usage.
// ─────────────────────────────────────────────────────────────

static void createDataDirectory() {
#ifdef _WIN32
    system("mkdir data 2>nul");
#else
    system("mkdir -p data 2>/dev/null");
#endif
}

static void showMainMenu() {
    cout << "\n==== Health Tracker ====\n"
         << "1. Login\n"
         << "2. Register\n"
         << "3. Exit\n"
         << "Choice: ";
}

int main() {
    createDataDirectory();
    AppFacade app;
    User* currentUser = nullptr;

    while (true) {
        showMainMenu();
        int choice;
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Invalid input.\n"; continue;
        }
        cin.ignore();

        if (choice == 1) {
            string username, password;
            cout << "Username: "; getline(cin, username);
            cout << "Password: "; getline(cin, password);

            if (!app.login(username, password, currentUser)) {
                cout << "Login failed. Invalid credentials.\n"; continue;
            }
            cout << "\nWelcome, " << currentUser->getName() << "!\n";

            while (true) {
                currentUser->displayMenu();
                if (!(cin >> choice)) {
                    cin.clear(); cin.ignore(10000, '\n');
                    cout << "Invalid input.\n"; continue;
                }
                cin.ignore();

                if (auto* patient = dynamic_cast<Patient*>(currentUser)) {
                    switch (choice) {
                        case 1: app.addHealthRecord(patient);    break;
                        case 2: patient->viewRecords();          break;
                        case 3: app.addMedicineReminder(patient);break;
                        case 4: patient->viewReminders();        break;
                        case 5: app.chatWithDoctorBot();         break;
                        case 6: patient->viewProfile();          break;
                        case 7: app.logout(currentUser); currentUser = nullptr; break;
                        default: cout << "Invalid choice.\n";
                    }
                    if (choice == 7) break;
                } else if (auto* doctor = dynamic_cast<Doctor*>(currentUser)) {
                    switch (choice) {
                        case 1: app.viewPatientRecords(doctor); break;
                        case 2: doctor->viewProfile();          break;
                        case 3: app.logout(currentUser); currentUser = nullptr; break;
                        default: cout << "Invalid choice.\n";
                    }
                    if (choice == 3) break;
                }
            }
        } else if (choice == 2) {
            string username, password, name, userType;
            int age;
            cout << "Username: "; getline(cin, username);
            if (username.empty()) { cout << "Username cannot be empty.\n"; continue; }
            cout << "Password: "; getline(cin, password);
            if (password.empty()) { cout << "Password cannot be empty.\n"; continue; }
            cout << "Register as (patient/doctor): "; getline(cin, userType);
            if (userType != "patient" && userType != "doctor") {
                cout << "Invalid type. Enter 'patient' or 'doctor'.\n"; continue;
            }
            cout << "Full Name: "; getline(cin, name);
            cout << "Age: ";
            while (!(cin >> age) || age <= 0) {
                cout << "Invalid age. Enter a positive number: ";
                cin.clear(); cin.ignore(10000, '\n');
            }
            cin.ignore();

            if (app.registerUser(username, password, name, age, userType))
                cout << "Registration successful!\n";
            else
                cout << "Username already taken.\n";
        } else if (choice == 3) {
            break;
        } else {
            cout << "Invalid choice (1-3).\n";
        }
    }

    app.saveAndExit();
    cout << "Goodbye! Thanks for using Health Tracker.\n";
    return 0;
}
