#include "skills.h"
#include <algorithm>
#include <numeric>

Skills::Skills() : UserBase(), communication_skill_score(0),
leadership_skill_score(0), problem_solving_score(0) {}

Skills::Skills(int id, const std::string& n, int comm, int lead, int prob)
    : UserBase(id, n), communication_skill_score(comm),
    leadership_skill_score(lead), problem_solving_score(prob) {
    try {
        validate();
    }
    catch (const std::exception& e) {
        throw;
    }
}

void Skills::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (communication_skill_score < 0 || communication_skill_score > 100)
        throw InvalidScoreException("Communication", communication_skill_score);
    if (leadership_skill_score < 0 || leadership_skill_score > 100)
        throw InvalidScoreException("Leadership", leadership_skill_score);
    if (problem_solving_score < 0 || problem_solving_score > 100)
        throw InvalidScoreException("Problem Solving", problem_solving_score);
}

std::vector<std::string> Skills::getTechnicalSkills() const { return technical_skills; }
std::vector<std::string> Skills::getSoftSkills() const { return soft_skills; }
std::vector<std::string> Skills::getProgrammingLanguages() const { return programming_languages; }
int Skills::getCommunicationSkillScore() const { return communication_skill_score; }
int Skills::getLeadershipSkillScore() const { return leadership_skill_score; }
int Skills::getProblemSolvingScore() const { return problem_solving_score; }
std::map<std::string, int> Skills::getSkillRatings() const { return skill_ratings; }

void Skills::addTechnicalSkill(const std::string& skill) {
    if (skill.empty()) throw EmptyFieldException("Technical Skill");
    if (std::find(technical_skills.begin(), technical_skills.end(), skill) != technical_skills.end()) {
        throw InvalidInputException("Technical skill '" + skill + "' already exists");
    }
    technical_skills.push_back(skill);
    updateLastModified();
}

void Skills::addSoftSkill(const std::string& skill) {
    if (skill.empty()) throw EmptyFieldException("Soft Skill");
    if (std::find(soft_skills.begin(), soft_skills.end(), skill) != soft_skills.end()) {
        throw InvalidInputException("Soft skill '" + skill + "' already exists");
    }
    soft_skills.push_back(skill);
    updateLastModified();
}

void Skills::addProgrammingLanguage(const std::string& lang) {
    if (lang.empty()) throw EmptyFieldException("Programming Language");
    if (std::find(programming_languages.begin(), programming_languages.end(), lang) != programming_languages.end()) {
        throw InvalidInputException("Programming language '" + lang + "' already exists");
    }
    programming_languages.push_back(lang);
    updateLastModified();
}

void Skills::setCommunicationSkillScore(int score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Communication", score);
    communication_skill_score = score;
    updateLastModified();
}

void Skills::setLeadershipSkillScore(int score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Leadership", score);
    leadership_skill_score = score;
    updateLastModified();
}

void Skills::setProblemSolvingScore(int score) {
    if (score < 0 || score > 100)
        throw InvalidScoreException("Problem Solving", score);
    problem_solving_score = score;
    updateLastModified();
}

void Skills::addSkillRating(const std::string& skill, int rating) {
    if (skill.empty()) throw EmptyFieldException("Skill");
    if (rating < 1 || rating > 10)
        throw InvalidInputException("Rating must be between 1 and 10");
    skill_ratings[skill] = rating;
    updateLastModified();
}

int Skills::getTotalSkillCount() const {
    return technical_skills.size() + soft_skills.size() + programming_languages.size();
}

double Skills::getAverageSkillScore() const {
    return (communication_skill_score + leadership_skill_score + problem_solving_score) / 3.0;
}

std::string Skills::getSkillLevel() const {
    double avg = getAverageSkillScore();
    if (avg >= 90) return "Expert";
    else if (avg >= 75) return "Advanced";
    else if (avg >= 60) return "Intermediate";
    else if (avg >= 40) return "Beginner";
    else return "Novice";
}

void Skills::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
        validate();

        file << "SKILLS\n";
        file << user_id << "\n" << name << "\n";
        file << communication_skill_score << "\n" << leadership_skill_score << "\n"
            << problem_solving_score << "\n";

        // Save technical skills
        file << technical_skills.size() << "\n";
        for (const auto& skill : technical_skills) {
            file << skill << "\n";
        }

        // Save soft skills
        file << soft_skills.size() << "\n";
        for (const auto& skill : soft_skills) {
            file << skill << "\n";
        }

        // Save programming languages
        file << programming_languages.size() << "\n";
        for (const auto& lang : programming_languages) {
            file << lang << "\n";
        }

        // Save skill ratings
        file << skill_ratings.size() << "\n";
        for (const auto& pair : skill_ratings) {
            file << pair.first << "\n" << pair.second << "\n";
        }
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save skills failed: " + std::string(e.what()));
    }
}

void Skills::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        file >> communication_skill_score >> leadership_skill_score >> problem_solving_score;
        file.ignore();

        // Load technical skills
        int techCount;
        file >> techCount;
        file.ignore();
        technical_skills.clear();
        for (int i = 0; i < techCount; i++) {
            std::string skill;
            std::getline(file, skill);
            technical_skills.push_back(skill);
        }

        // Load soft skills
        int softCount;
        file >> softCount;
        file.ignore();
        soft_skills.clear();
        for (int i = 0; i < softCount; i++) {
            std::string skill;
            std::getline(file, skill);
            soft_skills.push_back(skill);
        }

        // Load programming languages
        int langCount;
        file >> langCount;
        file.ignore();
        programming_languages.clear();
        for (int i = 0; i < langCount; i++) {
            std::string lang;
            std::getline(file, lang);
            programming_languages.push_back(lang);
        }

        // Load skill ratings
        int ratingCount;
        file >> ratingCount;
        file.ignore();
        skill_ratings.clear();
        for (int i = 0; i < ratingCount; i++) {
            std::string skill;
            int rating;
            std::getline(file, skill);
            file >> rating;
            file.ignore();
            skill_ratings[skill] = rating;
        }

        if (file.fail()) {
            throw DataCorruptedException("Failed to read skills data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load skills failed: " + std::string(e.what()));
    }
}

void Skills::display() const {
    std::cout << "===== Skills Information =====" << std::endl;
    std::cout << static_cast<const UserBase&>(*this) << std::endl;

    std::cout << "Technical Skills: ";
    for (const auto& skill : technical_skills) {
        std::cout << skill << "; ";
    }
    std::cout << std::endl;

    std::cout << "Soft Skills: ";
    for (const auto& skill : soft_skills) {
        std::cout << skill << "; ";
    }
    std::cout << std::endl;

    std::cout << "Programming Languages: ";
    for (const auto& lang : programming_languages) {
        std::cout << lang << "; ";
    }
    std::cout << std::endl;

    std::cout << "Communication Score: " << communication_skill_score << std::endl;
    std::cout << "Leadership Score: " << leadership_skill_score << std::endl;
    std::cout << "Problem Solving Score: " << problem_solving_score << std::endl;
    std::cout << "Average Score: " << getAverageSkillScore() << std::endl;
    std::cout << "Skill Level: " << getSkillLevel() << std::endl;

    if (!skill_ratings.empty()) {
        std::cout << "Skill Ratings:" << std::endl;
        for (const auto& pair : skill_ratings) {
            std::cout << "  " << pair.first << ": " << pair.second << "/10" << std::endl;
        }
    }
    std::cout << "=============================" << std::endl;
}