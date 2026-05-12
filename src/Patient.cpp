#include "Patient.h"
#include "TextFileAdapter.h"
#include <iostream>
#include <algorithm>
using namespace std;

Patient::Patient(const string& u, const string& n, int a)
    : User(u, n, a) {}

// ── Observer management ───────────────────────────────────────

void Patient::addObserver(IHealthObserver* observer) {
    observers.push_back(observer);
}

void Patient::removeObserver(IHealthObserver* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer),
                    observers.end());
}

// ── Core operations ───────────────────────────────────────────

void Patient::addRecord(const HealthRecord& record) {
    records.push_back(record);
    notifyRecordAdded(record);
    saveToFile();
}

void Patient::addReminder(const MedicineReminder& reminder) {
    reminders.push_back(reminder);
    notifyReminderAdded(reminder);
    saveToFile();
}

// ── Notifications ─────────────────────────────────────────────

void Patient::notifyRecordAdded(const HealthRecord& r) {
    for (auto* obs : observers)
        obs->onRecordAdded(name, r.getTemp(), r.getSymptoms());
}

void Patient::notifyReminderAdded(const MedicineReminder& r) {
    for (auto* obs : observers)
        obs->onReminderAdded(name, r.getName(), r.getTime());
}

// ── View helpers ──────────────────────────────────────────────

void Patient::viewRecords() const {
    if (records.empty()) { cout << "No records found.\n"; return; }
    cout << "\nYour Health Records:\n";
    for (const auto& r : records) r.display();
}

void Patient::viewReminders() const {
    if (reminders.empty()) { cout << "No reminders set.\n"; return; }
    cout << "\nYour Medicine Reminders:\n";
    for (const auto& r : reminders) r.display();
}

void Patient::displayMenu() const {
    cout << "\n==== Patient Menu ====\n"
         << "1. Add Health Record\n"
         << "2. View Health Records\n"
         << "3. Add Medicine Reminder\n"
         << "4. View Medicine Reminders\n"
         << "5. Chat with DoctorBot\n"
         << "6. View Profile\n"
         << "7. Logout\n"
         << "Choice: ";
}

// ── Persistence — delegated to Adapter ───────────────────────

void Patient::saveToFile() const {
    TextFileAdapter adapter;
    adapter.save(username, name, age, records, reminders);
}

void Patient::loadFromFile() {
    TextFileAdapter adapter;
    adapter.load(username, name, age, records, reminders);
}