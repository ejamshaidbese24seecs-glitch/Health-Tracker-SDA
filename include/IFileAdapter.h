#ifndef IFILE_ADAPTER_H
#define IFILE_ADAPTER_H

#include <string>
#include <vector>
using namespace std;

// Forward declarations
class HealthRecord;
class MedicineReminder;

// ============================================================
// STRUCTURAL PATTERN #2: Adapter
// Abstracts the persistence mechanism behind a uniform
// interface. The current system hard-codes plain-text file I/O
// inside Patient::saveToFile / loadFromFile, making it
// impossible to swap to a database or JSON format without
// changing Patient itself.
// With IFileAdapter, Patient delegates I/O entirely:
//   Patient → IFileAdapter → (TextFileAdapter | JsonAdapter | DBAdapter)
// SOLID: Open/Closed — add new storage backends without
// touching Patient. Dependency Inversion — Patient depends on
// the IFileAdapter abstraction, not on fstream directly.
// ============================================================
class IFileAdapter {
public:
    virtual ~IFileAdapter() = default;

    virtual void save(const string& username,
                      const string& name,
                      int age,
                      const vector<HealthRecord>& records,
                      const vector<MedicineReminder>& reminders) const = 0;

    // Returns false if the file/source does not exist yet
    virtual bool load(const string& username,
                      string& out_name,
                      int& out_age,
                      vector<HealthRecord>& out_records,
                      vector<MedicineReminder>& out_reminders) = 0;
};

#endif
