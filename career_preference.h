#ifndef CAREER_PREFERENCE_H
#define CAREER_PREFERENCE_H

#include "user_base.h"
#include <string>
#include <vector>

class CareerPreference : public UserBase {
private:
    std::vector<std::string> preferred_industries;
    double salary_expectation;
    std::string work_environment;
    std::string job_location_preference;
    bool remote_work_preference;
    int work_life_balance_priority;
    std::string job_security_preference;
    std::string company_size_preference;

protected:
    void validate() const override;

public:
    CareerPreference();
    CareerPreference(int id, const std::string& n, double salary,
        const std::string& env, const std::string& location,
        bool remote, int balance);

    // Getters
    std::vector<std::string> getPreferredIndustries() const;
    double getSalaryExpectation() const;
    std::string getWorkEnvironment() const;
    std::string getJobLocationPreference() const;
    bool getRemoteWorkPreference() const;
    int getWorkLifeBalancePriority() const;
    std::string getJobSecurityPreference() const;
    std::string getCompanySizePreference() const;

    // Setters
    void addPreferredIndustry(const std::string& industry);
    void setSalaryExpectation(double salary);
    void setWorkEnvironment(const std::string& env);
    void setJobLocationPreference(const std::string& location);
    void setRemoteWorkPreference(bool remote);
    void setWorkLifeBalancePriority(int balance);
    void setJobSecurityPreference(const std::string& security);
    void setCompanySizePreference(const std::string& size);

    // Additional methods
    double calculateMarketAlignment() const;
    std::string getSalaryCategory() const;

    // Overridden methods
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

#endif