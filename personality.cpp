#include "personality.h"
#include <algorithm>

Personality::Personality() : UserBase(), introvert_extrovert_score(5),
teamwork_preference(5), risk_taking_level(5),
emotional_intelligence_score(5), adaptability_score(5) {}

Personality::Personality(int id, const std::string& n, const std::string& type,
    int ie_score, int team, int risk, const std::string& decision,
    int ei, int adapt)
    : UserBase(id, n), personality_type(type), introvert_extrovert_score(ie_score),
    teamwork_preference(team), risk_taking_level(risk), decision_making_style(decision),
    emotional_intelligence_score(ei), adaptability_score(adapt) {
    try {
        validate();
    }
    catch (const std::exception& e) {
        throw;
    }
}

void Personality::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (personality_type.empty()) throw EmptyFieldException("Personality Type");
    if (introvert_extrovert_score < 1 || introvert_extrovert_score > 10)
        throw InvalidInputException("Introvert/Extrovert score must be between 1 and 10");
    if (teamwork_preference < 1 || teamwork_preference > 10)
        throw InvalidInputException("Teamwork preference must be between 1 and 10");
    if (risk_taking_level < 1 || risk_taking_level > 10)
        throw InvalidInputException("Risk taking level must be between 1 and 10");
    if (emotional_intelligence_score < 1 || emotional_intelligence_score > 10)
        throw InvalidInputException("Emotional intelligence score must be between 1 and 10");
    if (adaptability_score < 1 || adaptability_score > 10)
        throw InvalidInputException("Adaptability score must be between 1 and 10");
}

// Getters implementation
std::string Personality::getPersonalityType() const { return personality_type; }
int Personality::getIntrovertExtrovertScore() const { return introvert_extrovert_score; }
int Personality::getTeamworkPreference() const { return teamwork_preference; }
int Personality::getRiskTakingLevel() const { return risk_taking_level; }
std::string Personality::getDecisionMakingStyle() const { return decision_making_style; }
int Personality::getEmotionalIntelligenceScore() const { return emotional_intelligence_score; }
int Personality::getAdaptabilityScore() const { return adaptability_score; }

// Setters with validation
void Personality::setPersonalityType(const std::string& type) {
    if (type.empty()) throw EmptyFieldException("Personality Type");
    if (type.length() != 4) throw InvalidInputException("MBTI personality type must be 4 characters");
    personality_type = type;
    updateLastModified();
}

void Personality::setIntrovertExtrovertScore(int score) {
    if (score < 1 || score > 10)
        throw InvalidInputException("Introvert/Extrovert score must be between 1 and 10");
    introvert_extrovert_score = score;
    updateLastModified();
}

void Personality::setTeamworkPreference(int pref) {
    if (pref < 1 || pref > 10)
        throw InvalidInputException("Teamwork preference must be between 1 and 10");
    teamwork_preference = pref;
    updateLastModified();
}

void Personality::setRiskTakingLevel(int level) {
    if (level < 1 || level > 10)
        throw InvalidInputException("Risk taking level must be between 1 and 10");
    risk_taking_level = level;
    updateLastModified();
}

void Personality::setDecisionMakingStyle(const std::string& style) {
    if (style.empty()) throw EmptyFieldException("Decision Making Style");
    decision_making_style = style;
    updateLastModified();
}

void Personality::setEmotionalIntelligenceScore(int score) {
    if (score < 1 || score > 10)
        throw InvalidInputException("Emotional intelligence score must be between 1 and 10");
    emotional_intelligence_score = score;
    updateLastModified();
}

void Personality::setAdaptabilityScore(int score) {
    if (score < 1 || score > 10)
        throw InvalidInputException("Adaptability score must be between 1 and 10");
    adaptability_score = score;
    updateLastModified();
}

std::string Personality::getPersonalityCategory() const {
    if (introvert_extrovert_score <= 3) return "Strong Introvert";
    else if (introvert_extrovert_score <= 5) return "Moderate Introvert";
    else if (introvert_extrovert_score <= 7) return "Moderate Extrovert";
    else return "Strong Extrovert";
}

double Personality::calculateCompatibilityScore() const {
    return (introvert_extrovert_score + teamwork_preference + emotional_intelligence_score +
        adaptability_score + (11 - risk_taking_level)) / 5.0;
}

bool Personality::isLeadershipMaterial() const {
    return (teamwork_preference >= 7 && emotional_intelligence_score >= 7 &&
        adaptability_score >= 6 && risk_taking_level >= 5);
}

void Personality::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
        validate();

        file << "PERSONALITY\n";
        file << user_id << "\n" << name << "\n";
        file << personality_type << "\n";
        file << introvert_extrovert_score << "\n";
        file << teamwork_preference << "\n";
        file << risk_taking_level << "\n";
        file << decision_making_style << "\n";
        file << emotional_intelligence_score << "\n";
        file << adaptability_score << "\n";
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save personality failed: " + std::string(e.what()));
    }
}

void Personality::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        std::getline(file, personality_type);
        file >> introvert_extrovert_score;
        file >> teamwork_preference;
        file >> risk_taking_level;
        file.ignore();
        std::getline(file, decision_making_style);
        file >> emotional_intelligence_score;
        file >> adaptability_score;
        file.ignore();

        if (file.fail()) {
            throw DataCorruptedException("Failed to read personality data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load personality failed: " + std::string(e.what()));
    }
}

void Personality::display() const {
    std::cout << "===== Personality Information =====" << std::endl;
    std::cout << static_cast<const UserBase&>(*this) << std::endl;
    std::cout << "Personality Type (MBTI): " << personality_type << std::endl;
    std::cout << "Category: " << getPersonalityCategory() << std::endl;
    std::cout << "Introvert/Extrovert Score: " << introvert_extrovert_score << "/10" << std::endl;
    std::cout << "Teamwork Preference: " << teamwork_preference << "/10" << std::endl;
    std::cout << "Risk Taking Level: " << risk_taking_level << "/10" << std::endl;
    std::cout << "Decision Making Style: " << decision_making_style << std::endl;
    std::cout << "Emotional Intelligence: " << emotional_intelligence_score << "/10" << std::endl;
    std::cout << "Adaptability: " << adaptability_score << "/10" << std::endl;
    std::cout << "Compatibility Score: " << calculateCompatibilityScore() << "/10" << std::endl;
    std::cout << "Leadership Material: " << (isLeadershipMaterial() ? "Yes" : "No") << std::endl;
    std::cout << "===================================" << std::endl;
}