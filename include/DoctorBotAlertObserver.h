#ifndef DOCTORBOT_ALERT_OBSERVER_H
#define DOCTORBOT_ALERT_OBSERVER_H

#include "IHealthObserver.h"
#include <iostream>
using namespace std;

// ============================================================
// BEHAVIORAL PATTERN #1 (continued): Concrete Observer
// DoctorBotAlertObserver reacts to health events and prints
// automated analysis — decoupled from Patient entirely.
// ============================================================
class DoctorBotAlertObserver : public IHealthObserver {
public:
    void onRecordAdded(const string& patientName,
                       double temperature,
                       const vector<string>& symptoms) override
    {
        cout << "\n[DoctorBot Alert] Record added for " << patientName << ".\n";
        if (temperature > 38.0) {
            cout << "  >> High temperature detected (" << temperature
                 << "°C). Consider consulting a doctor.\n";
        }
        for (const auto& s : symptoms) {
            string lower = s;
            for (char& c : lower) c = tolower(c);
            if (lower.find("fever") != string::npos)
                cout << "  >> Fever symptom flagged. Rest and hydrate.\n";
            if (lower.find("breath") != string::npos)
                cout << "  >> Breathing issue flagged. Seek immediate care!\n";
        }
    }

    void onReminderAdded(const string& patientName,
                         const string& medicineName,
                         const string& time) override
    {
        cout << "\n[DoctorBot Alert] Reminder set for " << patientName
             << ": take " << medicineName << " at " << time << ".\n";
    }
};

#endif
