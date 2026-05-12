#ifndef IRESPONSE_STRATEGY_H
#define IRESPONSE_STRATEGY_H

#include <string>
using namespace std;

// ============================================================
// BEHAVIORAL PATTERN #2: Strategy
// Encapsulates a family of interchangeable response algorithms.
// SOLID: Open/Closed — add new strategies (e.g., ArabicBot,
// PediatricBot) without changing DoctorBot itself.
// ============================================================
class IResponseStrategy {
public:
    virtual ~IResponseStrategy() = default;
    virtual string respond(const string& lowercaseMessage) const = 0;
};

#endif
