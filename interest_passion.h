#ifndef INTEREST_PASSION_H
#define INTEREST_PASSION_H

#include "user_base.h"
#include <string>
#include <vector>

class InterestPassion : public UserBase {
private:
    std::string career_interest_area;
    std::vector<std::string> hobbies;
    std::string preferred_work_type;
    std::string creative_interest;
    std::string research_interest;
    std::string business_interest;
    double passion_intensity_score; // 1-10

protected:
    void validate() const override;

public:
    InterestPassion();
    InterestPassion(int id, const std::string& n, const std::string& career,
        const std::string& work, const std::string& creative,
        const std::string& research, const std::string& business);

    // Getters
    std::string getCareerInterestArea() const;
    std::vector<std::string> getHobbies() const;
    std::string getPreferredWorkType() const;
    std::string getCreativeInterest() const;
    std::string getResearchInterest() const;
    std::string getBusinessInterest() const;
    double getPassionIntensityScore() const;

    // Setters with validation
    void setCareerInterestArea(const std::string& career);
    void addHobby(const std::string& hobby);
    void setPreferredWorkType(const std::string& work);
    void setCreativeInterest(const std::string& creative);
    void setResearchInterest(const std::string& research);
    void setBusinessInterest(const std::string& business);
    void calculatePassionIntensity();

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

#endif