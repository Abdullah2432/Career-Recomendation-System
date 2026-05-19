#include "career_preference.h"
#include <algorithm>

CareerPreference::CareerPreference() : UserBase(), salary_expectation(0),
remote_work_preference(false), work_life_balance_priority(5),
job_security_preference("Medium"), company_size_preference("Medium") {}

CareerPreference::CareerPreference(int id, const std::string& n, double salary,
    const std::string& env, const std::string& location,
    bool remote, int balance)
    : UserBase(id, n), salary_expectation(salary), work_environment(env),
    job_location_preference(location), remote_work_preference(remote),
    work_life_balance_priority(balance), job_security_preference("Medium"),
    company_size_preference("Medium") {
    validate();
}

void CareerPreference::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (salary_expectation < 0) throw InvalidInputException("Salary expectation cannot be negative");
    if (work_life_balance_priority < 1 || work_life_balance_priority > 10)
        throw InvalidInputException("Work-life balance priority must be between 1 and 10");
}

std::vector<std::string> CareerPreference::getPreferredIndustries() const {
    return preferred_industries;
}
double CareerPreference::getSalaryExpectation() const { return salary_expectation; }
std::string CareerPreference::getWorkEnvironment() const { return work_environment; }
std::string CareerPreference::getJobLocationPreference() const { return job_location_preference; }
bool CareerPreference::getRemoteWorkPreference() const { return remote_work_preference; }
int CareerPreference::getWorkLifeBalancePriority() const { return work_life_balance_priority; }
std::string CareerPreference::getJobSecurityPreference() const { return job_security_preference; }
std::string CareerPreference::getCompanySizePreference() const { return company_size_preference; }

void CareerPreference::addPreferredIndustry(const std::string& industry) {
    if (industry.empty()) throw EmptyFieldException("Industry");
    if (std::find(preferred_industries.begin(), preferred_industries.end(), industry)
        != preferred_industries.end()) {
        throw InvalidInputException("Industry '" + industry + "' already exists");
    }
    preferred_industries.push_back(industry);
    updateLastModified();
}

void CareerPreference::setSalaryExpectation(double salary) {
    if (salary < 0) throw InvalidInputException("Salary expectation cannot be negative");
    salary_expectation = salary;
    updateLastModified();
}

void CareerPreference::setWorkEnvironment(const std::string& env) {
    if (env.empty()) throw EmptyFieldException("Work Environment");
    work_environment = env;
    updateLastModified();
}

void CareerPreference::setJobLocationPreference(const std::string& location) {
    if (location.empty()) throw EmptyFieldException("Job Location Preference");
    job_location_preference = location;
    updateLastModified();
}

void CareerPreference::setRemoteWorkPreference(bool remote) {
    remote_work_preference = remote;
    updateLastModified();
}

void CareerPreference::setWorkLifeBalancePriority(int balance) {
    if (balance < 1 || balance > 10)
        throw InvalidInputException("Work-life balance priority must be between 1 and 10");
    work_life_balance_priority = balance;
    updateLastModified();
}

void CareerPreference::setJobSecurityPreference(const std::string& security) {
    if (security.empty()) throw EmptyFieldException("Job Security Preference");
    job_security_preference = security;
    updateLastModified();
}

void CareerPreference::setCompanySizePreference(const std::string& size) {
    if (size.empty()) throw EmptyFieldException("Company Size Preference");
    company_size_preference = size;
    updateLastModified();
}

double CareerPreference::calculateMarketAlignment() const {
    double alignment = 5.0;
    if (remote_work_preference) alignment += 1.0;
    if (work_life_balance_priority > 7) alignment += 0.5;
    if (salary_expectation > 100000) alignment += 0.5;
    return std::min(alignment, 10.0);
}

std::string CareerPreference::getSalaryCategory() const {
    if (salary_expectation < 50000) return "Entry Level";
    else if (salary_expectation < 80000) return "Mid Level";
    else if (salary_expectation < 120000) return "Senior Level";
    else return "Executive Level";
}

void CareerPreference::saveToFile(std::ofstream& file) const {
    if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
    validate();

    file << "CAREER_PREFERENCE\n";
    file << user_id << "\n" << name << "\n";
    file << salary_expectation << "\n";
    file << work_environment << "\n";
    file << job_location_preference << "\n";
    file << remote_work_preference << "\n";
    file << work_life_balance_priority << "\n";
    file << job_security_preference << "\n";
    file << company_size_preference << "\n";

    file << preferred_industries.size() << "\n";
    for (const auto& industry : preferred_industries) {
        file << industry << "\n";
    }
}

void CareerPreference::loadFromFile(std::ifstream& file) {
    if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

    file >> user_id;
    file.ignore();
    std::getline(file, name);
    file >> salary_expectation;
    file.ignore();
    std::getline(file, work_environment);
    std::getline(file, job_location_preference);
    file >> remote_work_preference;
    file >> work_life_balance_priority;
    file.ignore();
    std::getline(file, job_security_preference);
    std::getline(file, company_size_preference);

    int industryCount;
    file >> industryCount;
    file.ignore();
    preferred_industries.clear();
    for (int i = 0; i < industryCount; i++) {
        std::string industry;
        std::getline(file, industry);
        preferred_industries.push_back(industry);
    }

    if (file.fail()) {
        throw DataCorruptedException("Failed to read career preferences data");
    }
    validate();
}

void CareerPreference::display() const {
    std::cout << "===== Career Preferences =====" << std::endl;
    std::cout << "User ID: " << getUserId() << std::endl;
    std::cout << "Name: " << getName() << std::endl;

    std::cout << "Preferred Industries: ";
    for (const auto& industry : preferred_industries) {
        std::cout << industry << "; ";
    }
    std::cout << std::endl;

    std::cout << "Salary Expectation: $" << salary_expectation << std::endl;
    std::cout << "Salary Category: " << getSalaryCategory() << std::endl;
    std::cout << "Work Environment: " << work_environment << std::endl;
    std::cout << "Job Location: " << job_location_preference << std::endl;
    std::cout << "Remote Work: " << (remote_work_preference ? "Yes" : "No") << std::endl;
    std::cout << "Work-Life Balance Priority: " << work_life_balance_priority << "/10" << std::endl;
    std::cout << "Job Security: " << job_security_preference << std::endl;
    std::cout << "Company Size: " << company_size_preference << std::endl;
    std::cout << "Market Alignment: " << calculateMarketAlignment() << "/10" << std::endl;
    std::cout << "==============================" << std::endl;
}