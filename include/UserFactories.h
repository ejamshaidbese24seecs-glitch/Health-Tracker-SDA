#ifndef USER_FACTORIES_H
#define USER_FACTORIES_H

#include "IUserFactory.h"
#include "Patient.h"
#include "Doctor.h"

// ============================================================
// CREATIONAL PATTERN #1 (continued): Concrete Factories
// Adding a new role (e.g., Nurse) means adding one new
// factory — zero changes to UserManager or main().
// ============================================================

class PatientFactory : public IUserFactory {
public:
    unique_ptr<User> create(const string& username,
                            const string& name,
                            int age) const override {
        return make_unique<Patient>(username, name, age);
    }
};

class DoctorFactory : public IUserFactory {
public:
    unique_ptr<User> create(const string& username,
                            const string& name,
                            int age) const override {
        return make_unique<Doctor>(username, name, age);
    }
};

#endif
