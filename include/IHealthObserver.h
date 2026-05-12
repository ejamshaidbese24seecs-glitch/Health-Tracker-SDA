#ifndef IHEALTH_OBSERVER_H
#define IHEALTH_OBSERVER_H

#include <string>
#include <vector>
using namespace std;

// ============================================================
// BEHAVIORAL PATTERN #1: Observer
// Defines the subscriber interface for health-related events.
// SOLID: Dependency Inversion - high-level modules depend on
// this abstraction, not concrete observer classes.
// ============================================================
class IHealthObserver {
public:
    virtual ~IHealthObserver() = default;

    // Called when a new health record is added
    virtual void onRecordAdded(const string& patientName,
                               double temperature,
                               const vector<string>& symptoms) = 0;

    // Called when a new medicine reminder is added
    virtual void onReminderAdded(const string& patientName,
                                 const string& medicineName,
                                 const string& time) = 0;
};

#endif
