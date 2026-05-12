#ifndef IUSER_FACTORY_H
#define IUSER_FACTORY_H

#include "User.h"
#include <memory>
#include <string>
using namespace std;

// ============================================================
// CREATIONAL PATTERN #1: Factory Method
// Defines an interface for creating User objects without
// specifying the concrete type in calling code.
// SOLID: Dependency Inversion — callers depend on IUserFactory,
// not on concrete Patient/Doctor constructors scattered
// throughout main() and UserManager.
// ============================================================
class IUserFactory {
public:
    virtual ~IUserFactory() = default;
    virtual unique_ptr<User> create(const string& username,
                                    const string& name,
                                    int age) const = 0;
};

#endif
