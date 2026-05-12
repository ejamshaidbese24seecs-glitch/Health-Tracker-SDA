#ifndef DOCTORBOT_H
#define DOCTORBOT_H

#include "IResponseStrategy.h"
#include "KeywordResponseStrategy.h"
#include <memory>
#include <vector>
#include <algorithm>
using namespace std;

// ============================================================
// BEHAVIORAL PATTERN #2 (continued): Context
// DoctorBot delegates response logic to IResponseStrategy.
// Swap strategies at runtime (e.g., setStrategy(new AIBot)).
// SOLID: Single Responsibility — DoctorBot orchestrates chat;
// response logic lives in strategy classes.
// ============================================================
class DoctorBot {
private:
    unique_ptr<IResponseStrategy> strategy;

public:
    explicit DoctorBot(unique_ptr<IResponseStrategy> s =
                           make_unique<KeywordResponseStrategy>())
        : strategy(move(s)) {}

    void setStrategy(unique_ptr<IResponseStrategy> s) {
        strategy = move(s);
    }

    string respondToMessage(const string& message) const {
        string lower = message;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        return strategy->respond(lower);
    }

    string analyzeSymptoms(const vector<string>& symptoms) const {
        string analysis;
        for (const auto& symptom : symptoms) {
            string lower = symptom;
            transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
            if (lower.find("fever") != string::npos) analysis += "Fever detected. ";
            if (lower.find("cough") != string::npos) analysis += "Cough detected. ";
            if (lower.find("breath") != string::npos) analysis += "Breathing issue — seek care! ";
        }
        return analysis.empty() ? "Your symptoms seem mild." : analysis;
    }
};

#endif
