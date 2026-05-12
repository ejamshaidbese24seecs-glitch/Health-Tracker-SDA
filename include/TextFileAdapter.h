#ifndef TEXT_FILE_ADAPTER_H
#define TEXT_FILE_ADAPTER_H

#include "IFileAdapter.h"
#include "HealthRecord.h"
#include "MedicineReminder.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace std;

// ============================================================
// STRUCTURAL PATTERN #2 (continued): Concrete Adapter
// Wraps the original plain-text file format.
// The "adaptee" here is the legacy fstream-based I/O that
// used to be embedded directly in Patient.cpp.
// Swapping to JSON storage = provide JsonFileAdapter, inject
// into Patient constructor — zero changes elsewhere.
// ============================================================
class TextFileAdapter : public IFileAdapter {
public:
    void save(const string& username,
              const string& name,
              int age,
              const vector<HealthRecord>& records,
              const vector<MedicineReminder>& reminders) const override
    {
        try {
            ofstream file("data/" + username + ".txt");
            if (!file) throw runtime_error("Cannot open file for writing: " + username);

            file << name << "\n" << age << "\n";

            for (const auto& r : records) {
                file << "RECORD\n" << r.getDate() << "\n" << r.getTemp() << "\n";
                for (const auto& s : r.getSymptoms()) file << s << "\n";
                file << ".\n";
            }
            for (const auto& r : reminders) {
                file << "REMINDER\n" << r.toString() << "\n";
            }
        } catch (const exception& e) {
            cerr << "[TextFileAdapter] Save error: " << e.what() << "\n";
        }
    }

    bool load(const string& username,
              string& out_name,
              int& out_age,
              vector<HealthRecord>& out_records,
              vector<MedicineReminder>& out_reminders) override
    {
        try {
            ifstream file("data/" + username + ".txt");
            if (!file) return false;  // New user — no file yet

            getline(file, out_name);
            file >> out_age;
            file.ignore();

            string line;
            while (getline(file, line)) {
                if (line == "RECORD") {
                    string date, symptom;
                    double temp;
                    vector<string> symptoms;

                    getline(file, date);
                    file >> temp;
                    file.ignore();
                    while (getline(file, symptom) && symptom != ".")
                        symptoms.push_back(symptom);

                    out_records.emplace_back(date, temp, symptoms);
                } else if (line == "REMINDER") {
                    string rs;
                    getline(file, rs);
                    size_t p1 = rs.find('|');
                    size_t p2 = rs.find('|', p1 + 1);
                    if (p1 == string::npos || p2 == string::npos)
                        throw runtime_error("Invalid reminder: " + rs);

                    out_reminders.emplace_back(
                        rs.substr(0, p1),
                        rs.substr(p1 + 1, p2 - p1 - 1),
                        rs.substr(p2 + 1));
                }
            }
            return true;
        } catch (const exception& e) {
            cerr << "[TextFileAdapter] Load error: " << e.what() << "\n";
            return false;
        }
    }
};

#endif
