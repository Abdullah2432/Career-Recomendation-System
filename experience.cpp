#include "experience.h"
#include <algorithm>

Experience::Experience() : UserBase(), work_experience_years(0),
current_employment_status("Unemployed") {}

Experience::Experience(int id, const std::string& n, int years, const std::string& status)
    : UserBase(id, n), work_experience_years(years), current_employment_status(status) {
    try {
        validate();
    }
    catch (const std::exception& e) {
        throw;
    }
}

void Experience::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (work_experience_years < 0)
        throw InvalidInputException("Work experience years cannot be negative");
    if (current_employment_status.empty())
        throw EmptyFieldException("Current Employment Status");
}

// Getters
std::vector<std::string> Experience::getInternshipExperiences() const {
    return internship_experiences;
}
int Experience::getWorkExperienceYears() const { return work_experience_years; }
std::vector<std::string> Experience::getVolunteerExperiences() const {
    return volunteer_experiences;
}
std::vector<std::string> Experience::getProjectExperiences() const {
    return project_experiences;
}
std::string Experience::getCurrentEmploymentStatus() const { return current_employment_status; }
std::string Experience::getHighestPositionHeld() const { return highest_position_held; }

// Setters
void Experience::addInternshipExperience(const std::string& internship) {
    if (internship.empty()) throw EmptyFieldException("Internship Experience");
    internship_experiences.push_back(internship);
    updateLastModified();
}

void Experience::setWorkExperienceYears(int years) {
    if (years < 0) throw InvalidInputException("Work experience years cannot be negative");
    work_experience_years = years;
    updateLastModified();
}

void Experience::addVolunteerExperience(const std::string& volunteer) {
    if (volunteer.empty()) throw EmptyFieldException("Volunteer Experience");
    volunteer_experiences.push_back(volunteer);
    updateLastModified();
}

void Experience::addProjectExperience(const std::string& project) {
    if (project.empty()) throw EmptyFieldException("Project Experience");
    project_experiences.push_back(project);
    updateLastModified();
}

void Experience::setCurrentEmploymentStatus(const std::string& status) {
    if (status.empty()) throw EmptyFieldException("Current Employment Status");
    current_employment_status = status;
    updateLastModified();
}

void Experience::setHighestPositionHeld(const std::string& position) {
    if (position.empty()) throw EmptyFieldException("Highest Position Held");
    highest_position_held = position;
    updateLastModified();
}

std::string Experience::getExperienceLevel() const {
    if (work_experience_years == 0) return "Entry Level";
    else if (work_experience_years <= 2) return "Junior";
    else if (work_experience_years <= 5) return "Mid-Level";
    else if (work_experience_years <= 10) return "Senior";
    else return "Expert/Lead";
}

double Experience::calculateExperienceScore() const {
    double score = work_experience_years * 0.8;
    score += internship_experiences.size() * 0.3;
    score += volunteer_experiences.size() * 0.2;
    score += project_experiences.size() * 0.5;
    return std::min(score, 10.0);
}

int Experience::getTotalProjects() const {
    return project_experiences.size();
}

void Experience::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
        validate();

        file << "EXPERIENCE\n";
        file << user_id << "\n" << name << "\n";
        file << work_experience_years << "\n";
        file << current_employment_status << "\n";
        file << highest_position_held << "\n";

        // Save internships
        file << internship_experiences.size() << "\n";
        for (const auto& internship : internship_experiences) {
            file << internship << "\n";
        }

        // Save volunteer experiences
        file << volunteer_experiences.size() << "\n";
        for (const auto& volunteer : volunteer_experiences) {
            file << volunteer << "\n";
        }

        // Save project experiences
        file << project_experiences.size() << "\n";
        for (const auto& project : project_experiences) {
            file << project << "\n";
        }
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save experience failed: " + std::string(e.what()));
    }
}

void Experience::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        file >> work_experience_years;
        file.ignore();
        std::getline(file, current_employment_status);
        std::getline(file, highest_position_held);

        // Load internships
        int internCount;
        file >> internCount;
        file.ignore();
        internship_experiences.clear();
        for (int i = 0; i < internCount; i++) {
            std::string internship;
            std::getline(file, internship);
            internship_experiences.push_back(internship);
        }

        // Load volunteer experiences
        int volunteerCount;
        file >> volunteerCount;
        file.ignore();
        volunteer_experiences.clear();
        for (int i = 0; i < volunteerCount; i++) {
            std::string volunteer;
            std::getline(file, volunteer);
            volunteer_experiences.push_back(volunteer);
        }

        // Load project experiences
        int projectCount;
        file >> projectCount;
        file.ignore();
        project_experiences.clear();
        for (int i = 0; i < projectCount; i++) {
            std::string project;
            std::getline(file, project);
            project_experiences.push_back(project);
        }

        if (file.fail()) {
            throw DataCorruptedException("Failed to read experience data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load experience failed: " + std::string(e.what()));
    }
}

void Experience::display() const {
    std::cout << "===== Experience Information =====" << std::endl;
    std::cout << static_cast<const UserBase&>(*this) << std::endl;
    std::cout << "Experience Level: " << getExperienceLevel() << std::endl;
    std::cout << "Work Experience: " << work_experience_years << " years" << std::endl;
    std::cout << "Experience Score: " << calculateExperienceScore() << "/10" << std::endl;
    std::cout << "Current Status: " << current_employment_status << std::endl;
    std::cout << "Highest Position: " << highest_position_held << std::endl;

    std::cout << "Internships (" << internship_experiences.size() << "): ";
    for (const auto& intern : internship_experiences) {
        std::cout << intern << "; ";
    }
    std::cout << std::endl;

    std::cout << "Volunteer Work (" << volunteer_experiences.size() << "): ";
    for (const auto& vol : volunteer_experiences) {
        std::cout << vol << "; ";
    }
    std::cout << std::endl;

    std::cout << "Projects (" << project_experiences.size() << "): ";
    for (const auto& proj : project_experiences) {
        std::cout << proj << "; ";
    }
    std::cout << std::endl;
    std::cout << "==================================" << std::endl;
}