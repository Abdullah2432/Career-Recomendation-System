#include "recommendation.h"
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>

// ... (rest of the implementation remains the same, but fix catch blocks)
// Change all: catch (const std::exception& e) to catch (const std::exception&)
Recommendation::Recommendation() : UserBase(), career_match_score(0),
job_market_demand_score(0), confidence_level(5),
personal_info(nullptr), skills(nullptr), aptitude_test(nullptr),
interest_passion(nullptr), personality(nullptr), career_preference(nullptr),
experience(nullptr) {}

Recommendation::Recommendation(int id, const std::string& n)
    : UserBase(id, n), career_match_score(0), job_market_demand_score(0),
    confidence_level(5), personal_info(nullptr), skills(nullptr),
    aptitude_test(nullptr), interest_passion(nullptr), personality(nullptr),
    career_preference(nullptr), experience(nullptr) {}

void Recommendation::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (career_match_score < 0 || career_match_score > 100)
        throw InvalidScoreException("Career Match", career_match_score);
    if (confidence_level < 1 || confidence_level > 10)
        throw InvalidInputException("Confidence level must be between 1 and 10");
}

// Getters
std::string Recommendation::getRecommendedCareer() const { return recommended_career; }
double Recommendation::getCareerMatchScore() const { return career_match_score; }
std::vector<std::string> Recommendation::getRecommendedCourses() const { return recommended_courses; }
std::vector<std::string> Recommendation::getRecommendedSkillsToLearn() const { return recommended_skills_to_learn; }
double Recommendation::getJobMarketDemandScore() const { return job_market_demand_score; }
std::string Recommendation::getRecommendationReason() const { return recommendation_reason; }
int Recommendation::getConfidenceLevel() const { return confidence_level; }
std::string Recommendation::getAlternativeCareer1() const { return alternative_career_1; }
std::string Recommendation::getAlternativeCareer2() const { return alternative_career_2; }

// Setters
void Recommendation::setRecommendedCareer(const std::string& career) {
    if (career.empty()) throw EmptyFieldException("Career");
    recommended_career = career;
    updateLastModified();
}

void Recommendation::setCareerMatchScore(double score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Career Match", score);
    career_match_score = score;
    updateLastModified();
}

void Recommendation::addRecommendedCourse(const std::string& course) {
    if (course.empty()) throw EmptyFieldException("Course");
    if (std::find(recommended_courses.begin(), recommended_courses.end(), course)
        != recommended_courses.end()) {
        throw InvalidInputException("Course '" + course + "' already exists");
    }
    recommended_courses.push_back(course);
    updateLastModified();
}

void Recommendation::addRecommendedSkill(const std::string& skill) {
    if (skill.empty()) throw EmptyFieldException("Skill");
    if (std::find(recommended_skills_to_learn.begin(), recommended_skills_to_learn.end(), skill)
        != recommended_skills_to_learn.end()) {
        throw InvalidInputException("Skill '" + skill + "' already exists");
    }
    recommended_skills_to_learn.push_back(skill);
    updateLastModified();
}

void Recommendation::setJobMarketDemandScore(double score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Job Market Demand", score);
    job_market_demand_score = score;
    updateLastModified();
}

void Recommendation::setRecommendationReason(const std::string& reason) {
    if (reason.empty()) throw EmptyFieldException("Recommendation Reason");
    recommendation_reason = reason;
    updateLastModified();
}

void Recommendation::setConfidenceLevel(int level) {
    if (level < 1 || level > 10)
        throw InvalidInputException("Confidence level must be between 1 and 10");
    confidence_level = level;
    updateLastModified();
}

void Recommendation::setAlternativeCareers(const std::string& alt1, const std::string& alt2) {
    alternative_career_1 = alt1;
    alternative_career_2 = alt2;
    updateLastModified();
}

// Set data references
void Recommendation::setPersonalInfo(const PersonalInfo* info) { personal_info = info; }
void Recommendation::setSkills(const Skills* s) { skills = s; }
void Recommendation::setAptitudeTest(const AptitudeTest<double>* apt) { aptitude_test = apt; }
void Recommendation::setInterestPassion(const InterestPassion* interest) { interest_passion = interest; }
void Recommendation::setPersonality(const Personality* pers) { personality = pers; }
void Recommendation::setCareerPreference(const CareerPreference* career) { career_preference = career; }
void Recommendation::setExperience(const Experience* exp) { experience = exp; }

void Recommendation::generateRecommendation() {
    try {
        if (!personal_info || !skills || !aptitude_test || !interest_passion ||
            !personality || !career_preference || !experience) {
            throw RecommendationException("Missing user data for recommendation generation");
        }

        // Analyze career interests and skills
        std::string career = interest_passion->getCareerInterestArea();

        // Calculate match score based on multiple factors
        double matchScore = 0;

        // Aptitude score contributes 30%
        if (aptitude_test) {
            matchScore += aptitude_test->getAverageScore() * 0.3;
        }

        // Skills score contributes 25%
        if (skills) {
            matchScore += skills->getAverageSkillScore() * 0.25;
        }

        // Experience score contributes 20%
        if (experience) {
            matchScore += experience->calculateExperienceScore() * 10 * 0.20;
        }

        // Personality compatibility contributes 15%
        if (personality) {
            matchScore += personality->calculateCompatibilityScore() * 10 * 0.15;
        }

        // Passion intensity contributes 10%
        if (interest_passion) {
            matchScore += interest_passion->getPassionIntensityScore() * 10 * 0.10;
        }

        career_match_score = std::min(matchScore, 100.0);
        recommended_career = career;

        // Generate additional recommendations
        recommended_courses = suggestCourses();
        recommended_skills_to_learn = identifySkillGaps();
        job_market_demand_score = calculateMarketDemand();
        recommendation_reason = generateReasoning();

        // Set confidence level
        if (career_match_score >= 80) confidence_level = 9;
        else if (career_match_score >= 70) confidence_level = 7;
        else if (career_match_score >= 60) confidence_level = 5;
        else confidence_level = 3;

        // Find alternatives
        findAlternatives();

        updateLastModified();
    }
    catch (const std::exception& e) {
        throw RecommendationException("Failed to generate recommendation: " + std::string(e.what()));
    }
}

double Recommendation::calculateCareerMatch(const std::string& career) const {
    // Simplified career matching algorithm
    double match = 50.0; // Base score

    if (interest_passion && interest_passion->getCareerInterestArea() == career) {
        match += 20;
    }

    if (aptitude_test && aptitude_test->getAverageScore() > 75) {
        match += 15;
    }

    if (skills && skills->getAverageSkillScore() > 70) {
        match += 10;
    }

    if (experience && experience->getWorkExperienceYears() > 0) {
        match += 5;
    }

    return std::min(match, 100.0);
}

std::vector<std::string> Recommendation::suggestCourses() const {
    std::vector<std::string> courses;

    try {
        if (!skills) throw RecommendationException("Skills data not available");

        // Suggest courses based on skill gaps
        if (skills->getAverageSkillScore() < 60) {
            courses.push_back("Fundamental Skills Development Course");
        }

        if (aptitude_test) {
            if (aptitude_test->getCodingTestScore() < 50) {
                courses.push_back("Introduction to Programming");
                courses.push_back("Data Structures and Algorithms");
            }

            if (aptitude_test->getAnalyticalSkillScore() < 50) {
                courses.push_back("Critical Thinking and Analysis");
                courses.push_back("Problem Solving Techniques");
            }

            if (aptitude_test->getVerbalAbilityScore() < 50) {
                courses.push_back("Business Communication");
                courses.push_back("Technical Writing");
            }
        }

        if (personality) {
            if (personality->getTeamworkPreference() < 5) {
                courses.push_back("Team Collaboration Workshop");
            }

            if (personality->getEmotionalIntelligenceScore() < 5) {
                courses.push_back("Emotional Intelligence Development");
            }
        }

        // Add career-specific courses
        if (!recommended_career.empty()) {
            courses.push_back("Advanced " + recommended_career + " Specialization");
            courses.push_back(recommended_career + " Industry Practices");
        }

        if (courses.empty()) {
            courses.push_back("Continuous Professional Development");
        }
    }
    catch (const std::exception& e) {
        throw RecommendationException("Failed to suggest courses: " + std::string(e.what()));
    }

    return courses;
}

std::vector<std::string> Recommendation::identifySkillGaps() const {
    std::vector<std::string> gaps;

    try {
        if (!skills) throw RecommendationException("Skills data not available");

        // Check for missing technical skills
        if (skills->getTechnicalSkills().empty()) {
            gaps.push_back("Technical Skills Development");
        }

        // Check programming language proficiency
        if (skills->getProgrammingLanguages().empty()) {
            gaps.push_back("Learn at least one programming language");
        }
        else if (skills->getProgrammingLanguages().size() < 2) {
            gaps.push_back("Add additional programming languages");
        }

        // Check soft skills
        if (skills->getCommunicationSkillScore() < 60) {
            gaps.push_back("Improve Communication Skills");
        }

        if (skills->getLeadershipSkillScore() < 40) {
            gaps.push_back("Develop Leadership Skills");
        }

        if (skills->getProblemSolvingScore() < 50) {
            gaps.push_back("Enhance Problem Solving Abilities");
        }

        if (aptitude_test) {
            std::string weakest = aptitude_test->getWeakestArea();
            gaps.push_back("Improve " + weakest);
        }

        if (gaps.empty()) {
            gaps.push_back("Continue skill refinement");
        }
    }
    catch (const std::exception& e) {
        throw RecommendationException("Failed to identify skill gaps: " + std::string(e.what()));
    }

    return gaps;
}

double Recommendation::calculateMarketDemand() const {
    double demand = 50.0; // Base demand

    try {
        if (!recommended_career.empty()) {
            // Technology roles have high demand
            if (recommended_career.find("Software") != std::string::npos ||
                recommended_career.find("Data") != std::string::npos ||
                recommended_career.find("AI") != std::string::npos) {
                demand += 30;
            }
            // Healthcare always in demand
            else if (recommended_career.find("Health") != std::string::npos ||
                recommended_career.find("Medical") != std::string::npos) {
                demand += 25;
            }
            // Finance has steady demand
            else if (recommended_career.find("Finance") != std::string::npos ||
                recommended_career.find("Business") != std::string::npos) {
                demand += 15;
            }
        }

        // Higher scores suggest more demand
        if (career_match_score > 75) demand += 10;

        return std::min(demand, 100.0);
    }
    catch (const std::exception& e) {
        return 50.0; // Default if error
    }
}

std::string Recommendation::generateReasoning() const {
    std::stringstream ss;

    ss << "This career recommendation is based on ";

    if (interest_passion) {
        ss << "your interest in " << interest_passion->getCareerInterestArea() << ", ";
    }

    if (aptitude_test) {
        ss << "your aptitude scores (average: " << std::fixed << std::setprecision(1)
            << aptitude_test->getAverageScore() << "), ";
    }

    if (skills) {
        ss << "your skill level (" << skills->getSkillLevel() << "), ";
    }

    if (personality) {
        ss << "your personality type (" << personality->getPersonalityType() << "), ";
    }

    if (experience) {
        ss << "and your experience level (" << experience->getExperienceLevel() << ").";
    }

    ss << " The match score of " << std::fixed << std::setprecision(1) << career_match_score
        << "% indicates a " << (career_match_score > 70 ? "strong" : "moderate")
        << " alignment with this career path.";

    return ss.str();
}

void Recommendation::findAlternatives() {
    // Provide alternative career options
    if (recommended_career == "Software Developer") {
        alternative_career_1 = "Data Scientist";
        alternative_career_2 = "DevOps Engineer";
    }
    else if (recommended_career == "Data Scientist") {
        alternative_career_1 = "Machine Learning Engineer";
        alternative_career_2 = "Business Analyst";
    }
    else if (recommended_career.find("Engineer") != std::string::npos) {
        alternative_career_1 = "Project Manager";
        alternative_career_2 = "Technical Consultant";
    }
    else {
        alternative_career_1 = "Related Technical Role";
        alternative_career_2 = "Management Position";
    }
}

void Recommendation::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
        validate();

        file << "RECOMMENDATION\n";
        file << user_id << "\n" << name << "\n";
        file << recommended_career << "\n";
        file << career_match_score << "\n";
        file << job_market_demand_score << "\n";
        file << recommendation_reason << "\n";
        file << confidence_level << "\n";
        file << alternative_career_1 << "\n";
        file << alternative_career_2 << "\n";

        // Save courses
        file << recommended_courses.size() << "\n";
        for (const auto& course : recommended_courses) {
            file << course << "\n";
        }

        // Save skills
        file << recommended_skills_to_learn.size() << "\n";
        for (const auto& skill : recommended_skills_to_learn) {
            file << skill << "\n";
        }
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save recommendation failed: " + std::string(e.what()));
    }
}

void Recommendation::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        std::getline(file, recommended_career);
        file >> career_match_score;
        file >> job_market_demand_score;
        file.ignore();
        std::getline(file, recommendation_reason);
        file >> confidence_level;
        file.ignore();
        std::getline(file, alternative_career_1);
        std::getline(file, alternative_career_2);

        // Load courses
        int courseCount;
        file >> courseCount;
        file.ignore();
        recommended_courses.clear();
        for (int i = 0; i < courseCount; i++) {
            std::string course;
            std::getline(file, course);
            recommended_courses.push_back(course);
        }

        // Load skills
        int skillCount;
        file >> skillCount;
        file.ignore();
        recommended_skills_to_learn.clear();
        for (int i = 0; i < skillCount; i++) {
            std::string skill;
            std::getline(file, skill);
            recommended_skills_to_learn.push_back(skill);
        }

        if (file.fail()) {
            throw DataCorruptedException("Failed to read recommendation data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load recommendation failed: " + std::string(e.what()));
    }
}

void Recommendation::display() const {
    std::cout << "\n===== CAREER RECOMMENDATION =====" << std::endl;
    std::cout << "User: " << name << " (ID: " << user_id << ")" << std::endl;
    std::cout << "\n*** Recommended Career: " << recommended_career << " ***" << std::endl;
    std::cout << "Match Score: " << std::fixed << std::setprecision(1) << career_match_score << "%" << std::endl;
    std::cout << "Confidence Level: " << confidence_level << "/10" << std::endl;
    std::cout << "Market Demand Score: " << job_market_demand_score << "%" << std::endl;

    std::cout << "\nReasoning:" << std::endl;
    std::cout << recommendation_reason << std::endl;

    std::cout << "\nRecommended Courses (" << recommended_courses.size() << "):" << std::endl;
    for (const auto& course : recommended_courses) {
        std::cout << "  • " << course << std::endl;
    }

    std::cout << "\nSkills to Develop (" << recommended_skills_to_learn.size() << "):" << std::endl;
    for (const auto& skill : recommended_skills_to_learn) {
        std::cout << "  • " << skill << std::endl;
    }

    std::cout << "\nAlternative Career Options:" << std::endl;
    std::cout << "  1. " << alternative_career_1 << std::endl;
    std::cout << "  2. " << alternative_career_2 << std::endl;

    std::cout << "\nLast Updated: " << last_modified << std::endl;
    std::cout << "================================" << std::endl;
}