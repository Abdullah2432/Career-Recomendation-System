#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include "exceptions.h"
#include "personal_info.h"
#include "skills.h"
#include "interest_passion.h"
#include "personality.h"
#include "career_preference.h"
#include "experience.h"
#include "aptitude_test.h"
#include "recommendation.h"
#include "ml_variables.h"
#include "data_manager.h"

class CareerRecommendationSystem {
private:
    DataManager dataManager;

public:
    CareerRecommendationSystem() : dataManager("user_data.txt") {}

    void run() {
        while (true) {
            displayMenu();
            int choice = getIntInput("Enter your choice: ");

            try {
                switch (choice) {
                case 1: createNewUser(); break;
                case 2: viewUserData(); break;
                case 3: updateUserData(); break;
                case 4: generateCareerRecommendation(); break;
                case 5: deleteUser(); break;
                case 6: viewAllUsers(); break;
                case 7: backupData(); break;
                case 8: restoreData(); break;
                case 9:
                    std::cout << "Exiting system. Goodbye!" << std::endl;
                    return;
                default:
                    throw InvalidInputException("Invalid menu choice");
                }
            }
            catch (const CareerSystemException& e) {
                std::cerr << "\nError: " << e.what() << std::endl;
                std::cout << "Please try again.\n" << std::endl;
            }
            catch (const std::exception& e) {
                std::cerr << "\nUnexpected Error: " << e.what() << std::endl;
                std::cout << "Please try again.\n" << std::endl;
            }
        }
    }

private:
    void displayMenu() {
        std::cout << "\n========================================\n";
        std::cout << "   CAREER RECOMMENDATION SYSTEM\n";
        std::cout << "========================================\n";
        std::cout << "  1. Create New User Profile\n";
        std::cout << "  2. View User Data\n";
        std::cout << "  3. Update User Data\n";
        std::cout << "  4. Generate Career Recommendation\n";
        std::cout << "  5. Delete User\n";
        std::cout << "  6. View All Users\n";
        std::cout << "  7. Backup Data\n";
        std::cout << "  8. Restore Data\n";
        std::cout << "  9. Exit\n";
        std::cout << "========================================\n";
    }

    int getIntInput(const std::string& prompt) {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
        }
    }

    double getDoubleInput(const std::string& prompt) {
        double value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
        }
    }

    std::string getStringInput(const std::string& prompt) {
        std::string value;
        std::cout << prompt;
        std::getline(std::cin, value);
        return value;
    }

    void createNewUser() {
        std::cout << "\n=== Create New User Profile ===\n";

        int userId = getIntInput("Enter User ID: ");

        if (dataManager.userExists(userId)) {
            throw InvalidInputException("User ID already exists");
        }

        // Personal Information
        std::cout << "\n--- Personal Information ---\n";
        std::string name = getStringInput("Name: ");
        int age = getIntInput("Age: ");
        std::string gender = getStringInput("Gender: ");
        std::string location = getStringInput("Location: ");
        std::string education = getStringInput("Education Level: ");
        std::string field = getStringInput("Field of Study: ");

        PersonalInfo personal(userId, name, age, gender, location, education, field);

        // Skills
        std::cout << "\n--- Skills ---\n";
        Skills skills(userId, name,
            getIntInput("Communication Score (0-100): "),
            getIntInput("Leadership Score (0-100): "),
            getIntInput("Problem Solving Score (0-100): "));

        std::cout << "Add Technical Skills (enter 'done' to finish):\n";
        while (true) {
            std::string skill = getStringInput("Technical Skill: ");
            if (skill == "done") break;
            try {
                skills.addTechnicalSkill(skill);
            }
            catch (const InvalidInputException& e) {
                std::cout << "Warning: " << e.what() << "\n";
            }
        }

        std::cout << "Add Programming Languages (enter 'done' to finish):\n";
        while (true) {
            std::string lang = getStringInput("Programming Language: ");
            if (lang == "done") break;
            try {
                skills.addProgrammingLanguage(lang);
            }
            catch (const InvalidInputException& e) {
                std::cout << "Warning: " << e.what() << "\n";
            }
        }

        // Aptitude Test
        std::cout << "\n--- Aptitude Test Scores ---\n";
        AptitudeTest<double> aptitude(userId, name,
            getDoubleInput("Logical Reasoning (0-100): "),
            getDoubleInput("Numerical Ability (0-100): "),
            getDoubleInput("Verbal Ability (0-100): "),
            getDoubleInput("Coding Test (0-100): "),
            getDoubleInput("Analytical Skill (0-100): "),
            getDoubleInput("Spatial Reasoning (0-100): "),
            getDoubleInput("Memory (0-100): "));

        // Interest & Passion
        std::cout << "\n--- Interest & Passion ---\n";
        InterestPassion interest(userId, name,
            getStringInput("Career Interest Area: "),
            getStringInput("Preferred Work Type: "),
            getStringInput("Creative Interest (or 'None'): "),
            getStringInput("Research Interest (or 'None'): "),
            getStringInput("Business Interest (or 'None'): "));

        std::cout << "Add Hobbies (enter 'done' to finish):\n";
        while (true) {
            std::string hobby = getStringInput("Hobby: ");
            if (hobby == "done") break;
            try {
                interest.addHobby(hobby);
            }
            catch (const InvalidInputException& e) {
                std::cout << "Warning: " << e.what() << "\n";
            }
        }

        // Personality
        std::cout << "\n--- Personality ---\n";
        Personality personality(userId, name,
            getStringInput("MBTI Personality Type (e.g., INTJ): "),
            getIntInput("Introvert/Extrovert Score (1-10): "),
            getIntInput("Teamwork Preference (1-10): "),
            getIntInput("Risk Taking Level (1-10): "),
            getStringInput("Decision Making Style: "),
            getIntInput("Emotional Intelligence (1-10): "),
            getIntInput("Adaptability (1-10): "));

        // Career Preferences
        std::cout << "\n--- Career Preferences ---\n";
        CareerPreference career(userId, name,
            getDoubleInput("Salary Expectation: $"),
            getStringInput("Work Environment: "),
            getStringInput("Job Location Preference: "),
            getStringInput("Remote Work Preference (yes/no): ") == "yes",
            getIntInput("Work-Life Balance Priority (1-10): "));

        std::cout << "Add Preferred Industries (enter 'done' to finish):\n";
        while (true) {
            std::string industry = getStringInput("Industry: ");
            if (industry == "done") break;
            try {
                career.addPreferredIndustry(industry);
            }
            catch (const InvalidInputException& e) {
                std::cout << "Warning: " << e.what() << "\n";
            }
        }

        // Experience
        std::cout << "\n--- Experience ---\n";
        Experience experience(userId, name,
            getIntInput("Years of Work Experience: "),
            getStringInput("Current Employment Status: "));

        // Create recommendation and ML objects
        Recommendation recommendation(userId, name);
        recommendation.setPersonalInfo(&personal);
        recommendation.setSkills(&skills);
        recommendation.setAptitudeTest(&aptitude);
        recommendation.setInterestPassion(&interest);
        recommendation.setPersonality(&personality);
        recommendation.setCareerPreference(&career);
        recommendation.setExperience(&experience);

        MLVariables ml(userId, name);

        // Save all data
        dataManager.saveAllData(personal, skills, aptitude, interest, personality,
            career, experience, recommendation, ml);

        std::cout << "\nUser profile created successfully!\n";
    }

    void viewUserData() {
        int userId = getIntInput("Enter User ID to view: ");

        PersonalInfo personal;
        personal.setUserId(userId);
        Skills skills;
        AptitudeTest<double> aptitude;
        InterestPassion interest;
        Personality personality;
        CareerPreference career;
        Experience experience;
        Recommendation recommendation;
        MLVariables ml;

        if (dataManager.loadAllData(personal, skills, aptitude, interest, personality,
            career, experience, recommendation, ml)) {
            personal.display();
            skills.display();
            aptitude.display();
            interest.display();
            personality.display();
            career.display();
            experience.display();
            recommendation.display();
            ml.display();
        }
    }

    void updateUserData() {
        int userId = getIntInput("Enter User ID to update: ");
        dataManager.deleteUserData(userId);
        std::cout << "Enter updated information:\n";
        createNewUser();
        std::cout << "\nUser data updated successfully!\n";
    }

    void generateCareerRecommendation() {
        int userId = getIntInput("Enter User ID for recommendation: ");

        PersonalInfo personal;
        personal.setUserId(userId);
        Skills skills;
        AptitudeTest<double> aptitude;
        InterestPassion interest;
        Personality personality;
        CareerPreference career;
        Experience experience;
        Recommendation recommendation;
        MLVariables ml;

        if (dataManager.loadAllData(personal, skills, aptitude, interest, personality,
            career, experience, recommendation, ml)) {

            recommendation.setPersonalInfo(&personal);
            recommendation.setSkills(&skills);
            recommendation.setAptitudeTest(&aptitude);
            recommendation.setInterestPassion(&interest);
            recommendation.setPersonality(&personality);
            recommendation.setCareerPreference(&career);
            recommendation.setExperience(&experience);

            recommendation.generateRecommendation();
            recommendation.display();

            std::cout << "\nDo you want to save this recommendation? (yes/no): ";
            std::string save;
            std::getline(std::cin, save);

            if (save == "yes") {
                std::cout << "Enter feedback (Positive/Negative/Neutral): ";
                std::string feedback;
                std::getline(std::cin, feedback);

                ml.setUserFeedback(feedback);
                ml.updateModel(0.1);

                dataManager.deleteUserData(userId);
                dataManager.saveAllData(personal, skills, aptitude, interest, personality,
                    career, experience, recommendation, ml);

                std::cout << "Recommendation saved successfully!\n";
            }
        }
    }

    void deleteUser() {
        int userId = getIntInput("Enter User ID to delete: ");

        std::cout << "Are you sure? (yes/no): ";
        std::string confirm;
        std::getline(std::cin, confirm);

        if (confirm == "yes") {
            dataManager.deleteUserData(userId);
            std::cout << "User deleted successfully!\n";
        }
    }

    void viewAllUsers() {
        std::vector<int> userIds = dataManager.getAllUserIds();

        if (userIds.empty()) {
            std::cout << "No users found.\n";
            return;
        }

        std::cout << "\n=== All Users ===\n";
        for (int id : userIds) {
            std::cout << "User ID: " << id << "\n";
        }
        std::cout << "Total users: " << userIds.size() << "\n";
    }

    void backupData() {
        std::string backupFile = getStringInput("Enter backup file name: ");
        dataManager.backupData(backupFile);
        std::cout << "Data backed up successfully to " << backupFile << "\n";
    }

    void restoreData() {
        std::string backupFile = getStringInput("Enter backup file name: ");

        std::cout << "This will overwrite current data. Continue? (yes/no): ";
        std::string confirm;
        std::getline(std::cin, confirm);

        if (confirm == "yes") {
            dataManager.restoreData(backupFile);
            std::cout << "Data restored successfully!\n";
        }
    }
};

int main() {
    try {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "  CAREER RECOMMENDATION SYSTEM\n";
        std::cout << "  With Inheritance & Error Handling\n";
        std::cout << "========================================\n";

        CareerRecommendationSystem system;
        system.run();

        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "\nFatal Error: " << e.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "\nUnknown fatal error occurred.\n";
        return 1;
    }
}