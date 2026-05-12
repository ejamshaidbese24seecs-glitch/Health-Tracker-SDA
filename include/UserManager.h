#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include "Patient.h"
#include "Doctor.h"
#include "IUserFactory.h"
using namespace std;

// ============================================================
// CREATIONAL PATTERN #2: Singleton
// Guarantees exactly one UserManager instance owns all user
// state. Original code passed UserManager by value risk;
// Singleton enforces single source of truth.
// SOLID: Single Responsibility — manages user persistence and
// authentication; nothing else.
//
// STRUCTURAL PATTERN #1: Facade (partial)
// UserManager exposes a simple interface (registerUser, login,
// getPatients, getDoctors) hiding the complexity of the
// unordered_map database, factory dispatch, and file I/O.
// ============================================================
class UserManager {
public:
    // Singleton access — thread-safe in C++11 and later
    static UserManager& instance();

    // Disable copy/move
    UserManager(const UserManager&)            = delete;
    UserManager& operator=(const UserManager&) = delete;

    bool registerUser(const string& username, const string& password,
                      const string& name, int age, const string& userType);

    bool login(const string& username, const string& password,
               string& out_userType);

    void saveUsers()    const;
    void loadUsers();
    void loadAllUsers();

    const vector<unique_ptr<Patient>>& getPatients() const { return patients; }
    const vector<unique_ptr<Doctor>>&  getDoctors()  const { return doctors; }

private:
    UserManager() = default;

    unordered_map<string, pair<string,string>> userDatabase; // username -> {password, type}
    vector<unique_ptr<Patient>> patients;
    vector<unique_ptr<Doctor>>  doctors;

    // Factory registry — maps type string to factory
    unordered_map<string, unique_ptr<IUserFactory>> factories;
    void registerFactories();
};

#endif
