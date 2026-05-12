#ifndef PATIENT_H
#define PATIENT_H

#include "User.h"
#include "HealthRecord.h"
#include "MedicineReminder.h"
#include "IHealthObserver.h"
#include <vector>
#include <memory>
using namespace std;

// ============================================================
// BEHAVIORAL PATTERN #1 (continued): Subject / Observable
// Patient is the event source. It holds a list of observers
// and notifies them when records or reminders are added.
// This removes the hard dependency on DoctorBot that existed
// in the original code (tight coupling via direct calls).
// ============================================================
class Patient : public User {
private:
    vector<HealthRecord>    records;
    vector<MedicineReminder> reminders;

    // Observer registry (non-owning raw ptrs — lifetime managed by caller)
    vector<IHealthObserver*> observers;

public:
    Patient(const string& u, const string& n, int a);

    // Observer management
    void addObserver(IHealthObserver* observer);
    void removeObserver(IHealthObserver* observer);

    // Core operations — notify observers after mutating state
    void addRecord(const HealthRecord& record);
    void addReminder(const MedicineReminder& reminder);

    void viewRecords()   const;
    void viewReminders() const;

    void displayMenu() const override;
    void saveToFile()  const override;
    void loadFromFile()      override;

    const vector<HealthRecord>& getRecords() const { return records; }

private:
    void notifyRecordAdded(const HealthRecord& r);
    void notifyReminderAdded(const MedicineReminder& r);
};

#endif
