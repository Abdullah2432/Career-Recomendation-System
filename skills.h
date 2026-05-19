#ifndef SKILLS_H
#define SKILLS_H

#include "user_base.h"
#include <string>
#include <vector>
#include <map>

class Skills : public UserBase {
private:
    std::vector<std::string> technical_skills;
    std::vector<std::string> soft_skills;
    std::vector<std::string> programming_languages;
    int communication_skill_score;
    int leadership_skill_score;
    int problem_solving_score;
    std::map<std::string, int> skill_ratings; // Skill name, rating 1-10

protected:
    void validate() const override;

public:
    Skills();
    Skills(int id, const std::string& n, int comm, int lead, int prob);

    // Getters
    std::vector<std::string> getTechnicalSkills() const;
    std::vector<std::string> getSoftSkills() const;
    std::vector<std::string> getProgrammingLanguages() const;
    int getCommunicationSkillScore() const;
    int getLeadershipSkillScore() const;
    int getProblemSolvingScore() const;
    std::map<std::string, int> getSkillRatings() const;

    // Setters with validation
    void addTechnicalSkill(const std::string& skill);
    void addSoftSkill(const std::string& skill);
    void addProgrammingLanguage(const std::string& lang);
    void setCommunicationSkillScore(int score);
    void setLeadershipSkillScore(int score);
    void setProblemSolvingScore(int score);
    void addSkillRating(const std::string& skill, int rating);

    // Additional functionality
    int getTotalSkillCount() const;
    double getAverageSkillScore() const;
    std::string getSkillLevel() const;

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

#endif