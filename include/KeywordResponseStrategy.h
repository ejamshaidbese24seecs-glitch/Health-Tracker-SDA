#ifndef KEYWORD_RESPONSE_STRATEGY_H
#define KEYWORD_RESPONSE_STRATEGY_H

#include "IResponseStrategy.h"

// ============================================================
// BEHAVIORAL PATTERN #2 (continued): Concrete Strategy
// Original DoctorBot logic extracted into its own strategy.
// New strategies (e.g., ML-backed) can replace this without
// touching DoctorBot or any calling code.
// ============================================================
class KeywordResponseStrategy : public IResponseStrategy {
public:
    string respond(const string& msg) const override {
        if (msg.find("hello") != string::npos || msg.find("hi") != string::npos)
            return "Hello! How can I help you?";
        if (msg.find("fever") != string::npos)
            return "For fever, I recommend rest and drinking plenty of fluids.\n"
                   "You can take paracetamol if needed.";
        if (msg.find("headache") != string::npos)
            return "Headaches can be caused by dehydration or stress.\n"
                   "Try drinking water and resting in a quiet place.";
        if (msg.find("cold") != string::npos)
            return "Cold is common. Focus on self-care; see a doctor if symptoms persist.";
        if (msg.find("breath") != string::npos)
            return "Seek immediate medical attention if you have severe breathing problems.";
        if (msg.find("medicine") != string::npos)
            return "You can add medicine reminders via the main menu (option 3).";
        if (msg.find("advice") != string::npos)
            return "General advice:\n- Eat healthy\n- Stay active\n"
                   "- Sleep enough\n- Manage stress";
        return "I'm here to help. Could you tell me more about your symptoms?";
    }
};

#endif
