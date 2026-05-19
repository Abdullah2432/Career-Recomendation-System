#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include <string>
#include <fstream>
#include <vector>
#include <memory>
#include "exceptions.h"
#include "personal_info.h"
#include "skills.h"
#include "aptitude_test.h"
#include "interest_passion.h"
#include "personality.h"
#include "career_preference.h"
#include "experience.h"
#include "recommendation.h"
#include "ml_variables.h"

class DataManager {
private:
    std::string data_file;

    template<typename T>
    void saveObject(std::ofstream& file, const T& object);

    template<typename T>
    void loadObject(std::ifstream& file, T& object);

public:
    DataManager(const std::string& filename = "user_data.txt");
    ~DataManager() = default;

    // Save all user data
    void saveAllData(const PersonalInfo& personal,
        const Skills& skills,
        const AptitudeTest<double>& aptitude,
        const InterestPassion& interest,
        const Personality& personality,
        const CareerPreference& career,
        const Experience& experience,
        const Recommendation& recommendation,
        const MLVariables& ml);

    // Load all user data
    bool loadAllData(PersonalInfo& personal,
        Skills& skills,
        AptitudeTest<double>& aptitude,
        InterestPassion& interest,
        Personality& personality,
        CareerPreference& career,
        Experience& experience,
        Recommendation& recommendation,
        MLVariables& ml);

    // Delete user data
    void deleteUserData(int userId);

    // Check if user exists
    bool userExists(int userId) const;

    // Backup and restore
    void backupData(const std::string& backupFile) const;
    void restoreData(const std::string& backupFile);

    // File validation
    bool validateFileIntegrity() const;
    void repairCorruptedData();

    // Get all user IDs
    std::vector<int> getAllUserIds() const;

    // Clear all data
    void clearAllData();
};

#endif