#include "HealthRecord.h"
#include <iostream>

HealthRecord::HealthRecord(const string& d, double temp, const vector<string>& symps)
    : date(d), temperature(temp), symptoms(symps) {}

void HealthRecord::display() const {
    cout << "\nDate: "  << date
         << "\nTemp: "  << temperature << "°C"
         << "\nSymptoms: ";
    for (const auto& s : symptoms) cout << s << ", ";
    cout << "\n";
}
