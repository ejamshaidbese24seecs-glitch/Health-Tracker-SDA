#include "UserManager.h"
#include "UserFactories.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;

// ── Singleton ─────────────────────────────────────────────────

UserManager& UserManager::instance() {
    static UserManager inst;   // Guaranteed single instance (C++11 §6.7)
    return inst;
}

// ── Factory registration ──────────────────────────────────────

void UserManager::registerFactories() {
    if (!factories.empty()) return;   // Already registered
    factories["patient"] = make_unique<PatientFactory>();
    factories["doctor"]  = make_unique<DoctorFactory>();
}

// ── Persistence ───────────────────────────────────────────────

void UserManager::loadUsers() {
    try {
        ifstream file("data/users.txt");
        if (!file) return;
        string line;
        while (getline(file, line)) {
            istringstream ss(line);
            string username, password, userType;
            if (getline(ss, username, ',') &&
                getline(ss, password, ',') &&
                getline(ss, userType))
            {
                userDatabase[username] = {password, userType};
            }
        }
    } catch (const exception& e) {
        cerr << "[UserManager] loadUsers error: " << e.what() << "\n";
    }
}

void UserManager::loadAllUsers() {
    registerFactories();

    for (const auto& [username, data] : userDatabase) {
        const auto& [password, userType] = data;
        auto it = factories.find(userType);
        if (it == factories.end()) continue;

        // Factory creates the object; we then cast to the concrete type
        auto user = it->second->create(username, "", 0);
        user->loadFromFile();

        if (userType == "patient")
            patients.emplace_back(dynamic_cast<Patient*>(user.release()));
        else if (userType == "doctor")
            doctors.emplace_back(dynamic_cast<Doctor*>(user.release()));
    }
}

void UserManager::saveUsers() const {
    try {
        ofstream file("data/users.txt");
        if (!file) throw runtime_error("Cannot open users.txt for writing");
        for (const auto& [username, data] : userDatabase)
            file << username << "," << data.first << "," << data.second << "\n";
    } catch (const exception& e) {
        cerr << "[UserManager] saveUsers error: " << e.what() << "\n";
    }
}

// ── Authentication & registration ────────────────────────────

bool UserManager::registerUser(const string& username, const string& password,
                               const string& name, int age, const string& userType)
{
    if (userDatabase.count(username)) return false;

    registerFactories();
    auto it = factories.find(userType);
    if (it == factories.end()) return false;

    userDatabase[username] = {password, userType};
    auto user = it->second->create(username, name, age);
    user->saveToFile();

    if (userType == "patient")
        patients.emplace_back(dynamic_cast<Patient*>(user.release()));
    else if (userType == "doctor")
        doctors.emplace_back(dynamic_cast<Doctor*>(user.release()));

    saveUsers();
    return true;
}

bool UserManager::login(const string& username, const string& password,
                        string& out_userType)
{
    auto it = userDatabase.find(username);
    if (it == userDatabase.end()) return false;
    if (it->second.first != password) return false;
    out_userType = it->second.second;
    return true;
}
