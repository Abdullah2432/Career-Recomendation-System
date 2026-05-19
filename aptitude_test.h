#ifndef APTITUDE_TEST_H
#define APTITUDE_TEST_H

#include "user_base.h"
#include <string>
#include <vector>
#include <map>

template<typename T>
class AptitudeTest : public UserBase {
private:
    T logical_reasoning_score;
    T numerical_ability_score;
    T verbal_ability_score;
    T coding_test_score;
    T analytical_skill_score;
    T spatial_reasoning_score;
    T memory_score;
    std::map<std::string, T> section_scores;
    std::string test_date;

protected:
    void validate() const override;

public:
    AptitudeTest();
    AptitudeTest(int id, const std::string& n, T logical, T numerical, T verbal,
        T coding, T analytical, T spatial, T memory);

    // Getters
    T getLogicalReasoningScore() const;
    T getNumericalAbilityScore() const;
    T getVerbalAbilityScore() const;
    T getCodingTestScore() const;
    T getAnalyticalSkillScore() const;
    T getSpatialReasoningScore() const;
    T getMemoryScore() const;
    std::string getTestDate() const;
    std::map<std::string, T> getSectionScores() const;

    // Setters with validation
    void setLogicalReasoningScore(T score);
    void setNumericalAbilityScore(T score);
    void setVerbalAbilityScore(T score);
    void setCodingTestScore(T score);
    void setAnalyticalSkillScore(T score);
    void setSpatialReasoningScore(T score);
    void setMemoryScore(T score);
    void setTestDate(const std::string& date);
    void addSectionScore(const std::string& section, T score);

    // Additional functionality
    T getAverageScore() const;
    T getHighestScore() const;
    T getLowestScore() const;
    std::string getPerformanceCategory() const;
    std::string getStrongestArea() const;
    std::string getWeakestArea() const;
    bool isEligibleForAdvancedCourses() const;

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

// Template implementation
template<typename T>
AptitudeTest<T>::AptitudeTest() : UserBase(), logical_reasoning_score(0),
numerical_ability_score(0), verbal_ability_score(0), coding_test_score(0),
analytical_skill_score(0), spatial_reasoning_score(0), memory_score(0) {
    test_date = "Not taken";
}

template<typename T>
AptitudeTest<T>::AptitudeTest(int id, const std::string& n, T logical, T numerical, T verbal,
    T coding, T analytical, T spatial, T memory)
    : UserBase(id, n), logical_reasoning_score(logical), numerical_ability_score(numerical),
    verbal_ability_score(verbal), coding_test_score(coding),
    analytical_skill_score(analytical), spatial_reasoning_score(spatial),
    memory_score(memory) {
    try {
        validate();
        test_date = created_date;
    }
    catch (const std::exception& e) {
        throw;
    }
}

template<typename T>
void AptitudeTest<T>::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");

    if constexpr (std::is_same_v<T, double> || std::is_same_v<T, float> || std::is_same_v<T, int>) {
        if (logical_reasoning_score < 0 || logical_reasoning_score > 100)
            throw InvalidScoreException("Logical Reasoning", logical_reasoning_score);
        if (numerical_ability_score < 0 || numerical_ability_score > 100)
            throw InvalidScoreException("Numerical Ability", numerical_ability_score);
        if (verbal_ability_score < 0 || verbal_ability_score > 100)
            throw InvalidScoreException("Verbal Ability", verbal_ability_score);
        if (coding_test_score < 0 || coding_test_score > 100)
            throw InvalidScoreException("Coding Test", coding_test_score);
        if (analytical_skill_score < 0 || analytical_skill_score > 100)
            throw InvalidScoreException("Analytical Skill", analytical_skill_score);
        if (spatial_reasoning_score < 0 || spatial_reasoning_score > 100)
            throw InvalidScoreException("Spatial Reasoning", spatial_reasoning_score);
        if (memory_score < 0 || memory_score > 100)
            throw InvalidScoreException("Memory", memory_score);
    }
}

// Getters
template<typename T>
T AptitudeTest<T>::getLogicalReasoningScore() const { return logical_reasoning_score; }

template<typename T>
T AptitudeTest<T>::getNumericalAbilityScore() const { return numerical_ability_score; }

template<typename T>
T AptitudeTest<T>::getVerbalAbilityScore() const { return verbal_ability_score; }

template<typename T>
T AptitudeTest<T>::getCodingTestScore() const { return coding_test_score; }

template<typename T>
T AptitudeTest<T>::getAnalyticalSkillScore() const { return analytical_skill_score; }

template<typename T>
T AptitudeTest<T>::getSpatialReasoningScore() const { return spatial_reasoning_score; }

template<typename T>
T AptitudeTest<T>::getMemoryScore() const { return memory_score; }

template<typename T>
std::string AptitudeTest<T>::getTestDate() const { return test_date; }

template<typename T>
std::map<std::string, T> AptitudeTest<T>::getSectionScores() const { return section_scores; }

// Setters
template<typename T>
void AptitudeTest<T>::setLogicalReasoningScore(T score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Logical Reasoning", score);
    logical_reasoning_score = score;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::setNumericalAbilityScore(T score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Numerical Ability", score);
    numerical_ability_score = score;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::setVerbalAbilityScore(T score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Verbal Ability", score);
    verbal_ability_score = score;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::setCodingTestScore(T score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Coding Test", score);
    coding_test_score = score;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::setAnalyticalSkillScore(T score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Analytical Skill", score);
    analytical_skill_score = score;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::setSpatialReasoningScore(T score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Spatial Reasoning", score);
    spatial_reasoning_score = score;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::setMemoryScore(T score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Memory", score);
    memory_score = score;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::setTestDate(const std::string& date) {
    if (date.empty()) throw EmptyFieldException("Test Date");
    test_date = date;
    updateLastModified();
}

template<typename T>
void AptitudeTest<T>::addSectionScore(const std::string& section, T score) {
    if (section.empty()) throw EmptyFieldException("Section");
    if (score < 0 || score > 100)
        throw InvalidScoreException(section, score);
    section_scores[section] = score;
    updateLastModified();
}

// Additional functionality
template<typename T>
T AptitudeTest<T>::getAverageScore() const {
    return (logical_reasoning_score + numerical_ability_score + verbal_ability_score +
        coding_test_score + analytical_skill_score + spatial_reasoning_score + memory_score) / 7.0;
}

template<typename T>
T AptitudeTest<T>::getHighestScore() const {
    T highest = logical_reasoning_score;
    highest = std::max(highest, numerical_ability_score);
    highest = std::max(highest, verbal_ability_score);
    highest = std::max(highest, coding_test_score);
    highest = std::max(highest, analytical_skill_score);
    highest = std::max(highest, spatial_reasoning_score);
    highest = std::max(highest, memory_score);
    return highest;
}

template<typename T>
T AptitudeTest<T>::getLowestScore() const {
    T lowest = logical_reasoning_score;
    lowest = std::min(lowest, numerical_ability_score);
    lowest = std::min(lowest, verbal_ability_score);
    lowest = std::min(lowest, coding_test_score);
    lowest = std::min(lowest, analytical_skill_score);
    lowest = std::min(lowest, spatial_reasoning_score);
    lowest = std::min(lowest, memory_score);
    return lowest;
}

template<typename T>
std::string AptitudeTest<T>::getPerformanceCategory() const {
    T avg = getAverageScore();
    if (avg >= 90) return "Outstanding";
    else if (avg >= 80) return "Excellent";
    else if (avg >= 70) return "Good";
    else if (avg >= 60) return "Above Average";
    else if (avg >= 50) return "Average";
    else if (avg >= 40) return "Below Average";
    else return "Needs Improvement";
}

template<typename T>
std::string AptitudeTest<T>::getStrongestArea() const {
    std::vector<std::pair<std::string, T>> scores = {
        {"Logical Reasoning", logical_reasoning_score},
        {"Numerical Ability", numerical_ability_score},
        {"Verbal Ability", verbal_ability_score},
        {"Coding", coding_test_score},
        {"Analytical Skill", analytical_skill_score},
        {"Spatial Reasoning", spatial_reasoning_score},
        {"Memory", memory_score}
    };

    auto maxElement = std::max_element(scores.begin(), scores.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });

    return maxElement->first;
}

template<typename T>
std::string AptitudeTest<T>::getWeakestArea() const {
    std::vector<std::pair<std::string, T>> scores = {
        {"Logical Reasoning", logical_reasoning_score},
        {"Numerical Ability", numerical_ability_score},
        {"Verbal Ability", verbal_ability_score},
        {"Coding", coding_test_score},
        {"Analytical Skill", analytical_skill_score},
        {"Spatial Reasoning", spatial_reasoning_score},
        {"Memory", memory_score}
    };

    auto minElement = std::min_element(scores.begin(), scores.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });

    return minElement->first;
}

template<typename T>
bool AptitudeTest<T>::isEligibleForAdvancedCourses() const {
    return getAverageScore() >= 75 && logical_reasoning_score >= 70 && analytical_skill_score >= 70;
}

// File operations
template<typename T>
void AptitudeTest<T>::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
        validate();

        file << "APTITUDE_TEST\n";
        file << user_id << "\n" << name << "\n";
        file << logical_reasoning_score << "\n";
        file << numerical_ability_score << "\n";
        file << verbal_ability_score << "\n";
        file << coding_test_score << "\n";
        file << analytical_skill_score << "\n";
        file << spatial_reasoning_score << "\n";
        file << memory_score << "\n";
        file << test_date << "\n";

        // Save section scores
        file << section_scores.size() << "\n";
        for (const auto& pair : section_scores) {
            file << pair.first << "\n" << pair.second << "\n";
        }
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save aptitude test failed: " + std::string(e.what()));
    }
}

template<typename T>
void AptitudeTest<T>::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        file >> logical_reasoning_score;
        file >> numerical_ability_score;
        file >> verbal_ability_score;
        file >> coding_test_score;
        file >> analytical_skill_score;
        file >> spatial_reasoning_score;
        file >> memory_score;
        file.ignore();
        std::getline(file, test_date);

        // Load section scores
        int sectionCount;
        file >> sectionCount;
        file.ignore();
        section_scores.clear();
        for (int i = 0; i < sectionCount; i++) {
            std::string section;
            T score;
            std::getline(file, section);
            file >> score;
            file.ignore();
            section_scores[section] = score;
        }

        if (file.fail()) {
            throw DataCorruptedException("Failed to read aptitude test data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load aptitude test failed: " + std::string(e.what()));
    }
}

template<typename T>
void AptitudeTest<T>::display() const {
    std::cout << "===== Aptitude Test Results =====" << std::endl;
    std::cout << static_cast<const UserBase&>(*this) << std::endl;
    std::cout << "Test Date: " << test_date << std::endl;
    std::cout << "Performance Category: " << getPerformanceCategory() << std::endl;
    std::cout << "Average Score: " << getAverageScore() << std::endl;
    std::cout << "Highest Score: " << getHighestScore() << std::endl;
    std::cout << "Lowest Score: " << getLowestScore() << std::endl;
    std::cout << "\nSection Scores:" << std::endl;
    std::cout << "Logical Reasoning: " << logical_reasoning_score << std::endl;
    std::cout << "Numerical Ability: " << numerical_ability_score << std::endl;
    std::cout << "Verbal Ability: " << verbal_ability_score << std::endl;
    std::cout << "Coding Test: " << coding_test_score << std::endl;
    std::cout << "Analytical Skill: " << analytical_skill_score << std::endl;
    std::cout << "Spatial Reasoning: " << spatial_reasoning_score << std::endl;
    std::cout << "Memory: " << memory_score << std::endl;

    if (!section_scores.empty()) {
        std::cout << "\nAdditional Sections:" << std::endl;
        for (const auto& pair : section_scores) {
            std::cout << pair.first << ": " << pair.second << std::endl;
        }
    }

    std::cout << "\nStrongest Area: " << getStrongestArea() << std::endl;
    std::cout << "Weakest Area: " << getWeakestArea() << std::endl;
    std::cout << "Eligible for Advanced Courses: " << (isEligibleForAdvancedCourses() ? "Yes" : "No") << std::endl;
    std::cout << "=================================" << std::endl;
}

#endif