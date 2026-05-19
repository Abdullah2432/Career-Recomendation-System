#ifndef PERSONALITY_H
#define PERSONALITY_H

#include "user_base.h"
#include <string>

class Personality : public UserBase {
private:
    std::string personality_type; // MBTI type
    int introvert_extrovert_score; // 1-10 (1=introvert, 10=extrovert)
    int teamwork_preference; // 1-10
    int risk_taking_level; // 1-10
    std::string decision_making_style;
    int emotional_intelligence_score; // 1-10
    int adaptability_score; // 1-10

protected:
    void validate() const override;

public:
    Personality();
    Personality(int id, const std::string& n, const std::string& type,
        int ie_score, int team, int risk, const std::string& decision,
        int ei, int adapt);

    // Getters
    std::string getPersonalityType() const;
    int getIntrovertExtrovertScore() const;
    int getTeamworkPreference() const;
    int getRiskTakingLevel() const;
    std::string getDecisionMakingStyle() const;
    int getEmotionalIntelligenceScore() const;
    int getAdaptabilityScore() const;

    // Setters with validation
    void setPersonalityType(const std::string& type);
    void setIntrovertExtrovertScore(int score);
    void setTeamworkPreference(int pref);
    void setRiskTakingLevel(int level);
    void setDecisionMakingStyle(const std::string& style);
    void setEmotionalIntelligenceScore(int score);
    void setAdaptabilityScore(int score);

    // Additional functionality
    std::string getPersonalityCategory() const;
    double calculateCompatibilityScore() const;
    bool isLeadershipMaterial() const;

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

#endif