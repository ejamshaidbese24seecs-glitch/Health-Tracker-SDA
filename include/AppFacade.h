#ifndef APP_FACADE_H
#define APP_FACADE_H

#include "UserManager.h"
#include "DoctorBot.h"
#include "DoctorBotAlertObserver.h"
#include "Patient.h"
#include "Doctor.h"
#include "HealthRecord.h"
#include "MedicineReminder.h"
#include <iostream>
#include <limits>
using namespace std;

// ============================================================
// STRUCTURAL PATTERN #1: Facade
// AppFacade provides one clean entry-point for all high-level
// use cases (login, register, add record, chat, etc.).
// main() calls AppFacade only — it has zero knowledge of
// UserManager internals, DoctorBot strategies, or observers.
// SOLID: Single Responsibility — main() just runs the loop;
// all workflow logic lives here.
// ============================================================
class AppFacade {
public:
    AppFacade()
        : userManager(UserManager::instance())
        , doctorBot()
        , alertObserver(make_unique<DoctorBotAlertObserver>())
    {
        userManager.loadUsers();
        userManager.loadAllUsers();

        // Attach observer to every loaded patient
        attachObserverToAllPatients();
    }

    // ── Public Facade Operations ──────────────────────────────

    bool login(const string& username, const string& password,
               User*& out_user)
    {
        string userType;
        if (!userManager.login(username, password, userType)) return false;

        if (userType == "patient") {
            for (auto& p : userManager.getPatients()) {
                if (p->getUsername() == username) { out_user = p.get(); return true; }
            }
        } else if (userType == "doctor") {
            for (auto& d : userManager.getDoctors()) {
                if (d->getUsername() == username) { out_user = d.get(); return true; }
            }
        }
        return false;
    }

    bool registerUser(const string& username, const string& password,
                      const string& name, int age, const string& userType)
    {
        bool ok = userManager.registerUser(username, password, name, age, userType);
        if (ok && userType == "patient") {
            // Attach observer to newly registered patient
            for (auto& p : userManager.getPatients()) {
                if (p->getUsername() == username) {
                    p->addObserver(alertObserver.get());
                    break;
                }
            }
        }
        return ok;
    }

    void addHealthRecord(Patient* patient) {
        string date, symptom;
        double temp;
        vector<string> symptoms;

        cout << "Enter date (DD-MM-YYYY): ";
        getline(cin, date);
        cout << "Enter temperature (Celsius): ";
        while (!(cin >> temp)) {
            cout << "Invalid. Enter a number: ";
            cin.clear(); cin.ignore(10000, '\n');
        }
        cin.ignore();
        cout << "Enter symptoms (blank line to finish):\n";
        while (getline(cin, symptom) && !symptom.empty())
            symptoms.push_back(symptom);

        patient->addRecord(HealthRecord(date, temp, symptoms));
        cout << "\nRecord added.\n";

        // Symptom analysis via DoctorBot (no coupling to Patient)
        cout << "\n[DoctorBot Analysis] " << doctorBot.analyzeSymptoms(symptoms) << "\n";
    }

    void addMedicineReminder(Patient* patient) {
        string name, time, dosage;
        cout << "Medicine Name: ";  getline(cin, name);
        cout << "Time (e.g., 08:00 AM): "; getline(cin, time);
        cout << "Dosage (e.g., 1 tablet): "; getline(cin, dosage);
        patient->addReminder(MedicineReminder(name, time, dosage));
        cout << "Reminder added.\n";
    }

    void chatWithDoctorBot() {
        cout << "\n=== DoctorBot Chat ===\n(type 'bye' to exit)\n";
        string message;
        while (true) {
            cout << "You: ";
            getline(cin, message);
            string lower = message;
            for (char& c : lower) c = tolower(c);
            if (lower == "bye") { cout << "DoctorBot: Goodbye! Take care.\n"; break; }
            cout << "DoctorBot: " << doctorBot.respondToMessage(message) << "\n";
        }
    }

    void viewPatientRecords(Doctor* doctor) {
        doctor->viewPatientRecords(userManager.getPatients());
    }

    void logout(User* user) {
        if (auto* p = dynamic_cast<Patient*>(user)) p->saveToFile();
        cout << "Logged out successfully.\n";
    }

    void saveAndExit() {
        userManager.saveUsers();
    }

private:
    UserManager&                      userManager;
    DoctorBot                         doctorBot;
    unique_ptr<DoctorBotAlertObserver> alertObserver;

    void attachObserverToAllPatients() {
        for (auto& p : userManager.getPatients())
            p->addObserver(alertObserver.get());
    }
};

#endif
