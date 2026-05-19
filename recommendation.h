#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include "user_base.h"
#include "personal_info.h"
#include "skills.h"
#include "aptitude_test.h"
#include "interest_passion.h"
#include "personality.h"
#include "career_preference.h"
#include "experience.h"
#include <string>
#include <vector>

class Recommendation : public UserBase {
private:
    std::string recommended_career;
    double career_match_score;
    std::vector<std::string> recommended_courses;
    std::vector<std::string> recommended_skills_to_learn;
    double job_market_demand_score;
    std::string recommendation_reason;
    int confidence_level; // 1-10
    std::string alternative_career_1;
    std::string alternative_career_2;

    // Composition - references to other user data
    const PersonalInfo* personal_info;
    const Skills* skills;
    const AptitudeTest<double>* aptitude_test;
    const InterestPassion* interest_passion;
    const Personality* personality;
    const CareerPreference* career_preference;
    const Experience* experience;

protected:
    void validate() const override;

public:
    Recommendation();
    Recommendation(int id, const std::string& n);
    ~Recommendation() = default;

    // Getters
    std::string getRecommendedCareer() const;
    double getCareerMatchScore() const;
    std::vector<std::string> getRecommendedCourses() const;
    std::vector<std::string> getRecommendedSkillsToLearn() const;
    double getJobMarketDemandScore() const;
    std::string getRecommendationReason() const;
    int getConfidenceLevel() const;
    std::string getAlternativeCareer1() const;
    std::string getAlternativeCareer2() const;

    // Setters
    void setRecommendedCareer(const std::string& career);
    void setCareerMatchScore(double score);
    void addRecommendedCourse(const std::string& course);
    void addRecommendedSkill(const std::string& skill);
    void setJobMarketDemandScore(double score);
    void setRecommendationReason(const std::string& reason);
    void setConfidenceLevel(int level);
    void setAlternativeCareers(const std::string& alt1, const std::string& alt2);

    // Set data references
    void setPersonalInfo(const PersonalInfo* info);
    void setSkills(const Skills* s);
    void setAptitudeTest(const AptitudeTest<double>* apt);
    void setInterestPassion(const InterestPassion* interest);
    void setPersonality(const Personality* pers);
    void setCareerPreference(const CareerPreference* career);
    void setExperience(const Experience* exp);

    // Recommendation engine methods
    void generateRecommendation();
    double calculateCareerMatch(const std::string& career) const;
    std::vector<std::string> suggestCourses() const;
    std::vector<std::string> identifySkillGaps() const;
    double calculateMarketDemand() const;
    std::string generateReasoning() const;
    void findAlternatives();

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

#endif