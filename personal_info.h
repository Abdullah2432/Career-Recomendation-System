#ifndef PERSONAL_INFO_H
#define PERSONAL_INFO_H

#include "user_base.h"

class PersonalInfo : public UserBase {
private:
    int age;
    std::string gender;
    std::string location;
    std::string education_level;
    std::string field_of_study;

protected:
    void validate() const override;

public:
    PersonalInfo();
    PersonalInfo(int id, const std::string& n, int a, const std::string& g,
        const std::string& loc, const std::string& edu, const std::string& field);

    // Copy constructor
    PersonalInfo(const PersonalInfo& other);

    // Assignment operator
    PersonalInfo& operator=(const PersonalInfo& other);

    // Getters
    int getAge() const;
    std::string getGender() const;
    std::string getLocation() const;
    std::string getEducationLevel() const;
    std::string getFieldOfStudy() const;

    // Setters with validation
    void setAge(int a);
    void setGender(const std::string& g);
    void setLocation(const std::string& loc);
    void setEducationLevel(const std::string& edu);
    void setFieldOfStudy(const std::string& field);

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

// Non-member operator<< declaration
std::ostream& operator<<(std::ostream& os, const PersonalInfo& info);

#endif