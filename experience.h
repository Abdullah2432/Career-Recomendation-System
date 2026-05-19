#ifndef EXPERIENCE_H
#define EXPERIENCE_H

#include "user_base.h"
#include <string>
#include <vector>

class Experience : public UserBase {
private:
    std::vector<std::string> internship_experiences;
    int work_experience_years;
    std::vector<std::string> volunteer_experiences;
    std::vector<std::string> project_experiences;
    std::string current_employment_status;
    std::string highest_position_held;

protected:
    void validate() const override;

public:
    Experience();
    Experience(int id, const std::string& n, int years, const std::string& status);

    // Getters
    std::vector<std::string> getInternshipExperiences() const;
    int getWorkExperienceYears() const;
    std::vector<std::string> getVolunteerExperiences() const;
    std::vector<std::string> getProjectExperiences() const;
    std::string getCurrentEmploymentStatus() const;
    std::string getHighestPositionHeld() const;

    // Setters with validation
    void addInternshipExperience(const std::string& internship);
    void setWorkExperienceYears(int years);
    void addVolunteerExperience(const std::string& volunteer);
    void addProjectExperience(const std::string& project);
    void setCurrentEmploymentStatus(const std::string& status);
    void setHighestPositionHeld(const std::string& position);

    // Additional functionality
    std::string getExperienceLevel() const;
    double calculateExperienceScore() const;
    int getTotalProjects() const;

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

#endif