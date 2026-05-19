#include "interest_passion.h"
#include <algorithm>

InterestPassion::InterestPassion() : UserBase(), passion_intensity_score(0.0) {}

InterestPassion::InterestPassion(int id, const std::string& n, const std::string& career,
    const std::string& work, const std::string& creative,
    const std::string& research, const std::string& business)
    : UserBase(id, n), career_interest_area(career), preferred_work_type(work),
    creative_interest(creative), research_interest(research),
    business_interest(business), passion_intensity_score(0.0) {
    try {
        validate();
        calculatePassionIntensity();
    }
    catch (const std::exception& e) {
        throw;
    }
}

void InterestPassion::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (career_interest_area.empty()) throw EmptyFieldException("Career Interest Area");
    if (preferred_work_type.empty()) throw EmptyFieldException("Preferred Work Type");
}

std::string InterestPassion::getCareerInterestArea() const { return career_interest_area; }
std::vector<std::string> InterestPassion::getHobbies() const { return hobbies; }
std::string InterestPassion::getPreferredWorkType() const { return preferred_work_type; }
std::string InterestPassion::getCreativeInterest() const { return creative_interest; }
std::string InterestPassion::getResearchInterest() const { return research_interest; }
std::string InterestPassion::getBusinessInterest() const { return business_interest; }
double InterestPassion::getPassionIntensityScore() const { return passion_intensity_score; }

void InterestPassion::setCareerInterestArea(const std::string& career) {
    if (career.empty()) throw EmptyFieldException("Career Interest Area");
    career_interest_area = career;
    calculatePassionIntensity();
    updateLastModified();
}

void InterestPassion::addHobby(const std::string& hobby) {
    if (hobby.empty()) throw EmptyFieldException("Hobby");
    if (std::find(hobbies.begin(), hobbies.end(), hobby) != hobbies.end()) {
        throw InvalidInputException("Hobby '" + hobby + "' already exists");
    }
    hobbies.push_back(hobby);
    calculatePassionIntensity();
    updateLastModified();
}

void InterestPassion::setPreferredWorkType(const std::string& work) {
    if (work.empty()) throw EmptyFieldException("Preferred Work Type");
    preferred_work_type = work;
    calculatePassionIntensity();
    updateLastModified();
}

void InterestPassion::setCreativeInterest(const std::string& creative) {
    creative_interest = creative;
    calculatePassionIntensity();
    updateLastModified();
}

void InterestPassion::setResearchInterest(const std::string& research) {
    research_interest = research;
    calculatePassionIntensity();
    updateLastModified();
}

void InterestPassion::setBusinessInterest(const std::string& business) {
    business_interest = business;
    calculatePassionIntensity();
    updateLastModified();
}

void InterestPassion::calculatePassionIntensity() {
    passion_intensity_score = 5.0; // Base score

    // Add points based on number of hobbies
    passion_intensity_score += std::min(static_cast<int>(hobbies.size()), 5) * 0.5;

    // Add points for having creative interest
    if (!creative_interest.empty() && creative_interest != "None") {
        passion_intensity_score += 1.0;
    }

    // Add points for research interest
    if (!research_interest.empty() && research_interest != "None") {
        passion_intensity_score += 1.0;
    }

    // Add points for business interest
    if (!business_interest.empty() && business_interest != "None") {
        passion_intensity_score += 1.0;
    }

    // Cap the score at 10
    passion_intensity_score = std::min(passion_intensity_score, 10.0);
}

void InterestPassion::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
        validate();

        file << "INTEREST_PASSION\n";
        file << user_id << "\n" << name << "\n";
        file << career_interest_area << "\n";
        file << preferred_work_type << "\n";
        file << creative_interest << "\n";
        file << research_interest << "\n";
        file << business_interest << "\n";
        file << passion_intensity_score << "\n";

        // Save hobbies
        file << hobbies.size() << "\n";
        for (const auto& hobby : hobbies) {
            file << hobby << "\n";
        }
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save interests failed: " + std::string(e.what()));
    }
}

void InterestPassion::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        std::getline(file, career_interest_area);
        std::getline(file, preferred_work_type);
        std::getline(file, creative_interest);
        std::getline(file, research_interest);
        std::getline(file, business_interest);
        file >> passion_intensity_score;
        file.ignore();

        // Load hobbies
        int hobbyCount;
        file >> hobbyCount;
        file.ignore();
        hobbies.clear();
        for (int i = 0; i < hobbyCount; i++) {
            std::string hobby;
            std::getline(file, hobby);
            hobbies.push_back(hobby);
        }

        if (file.fail()) {
            throw DataCorruptedException("Failed to read interest data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load interests failed: " + std::string(e.what()));
    }
}

void InterestPassion::display() const {
    std::cout << "===== Interest & Passion Information =====" << std::endl;
    std::cout << static_cast<const UserBase&>(*this) << std::endl;
    std::cout << "Career Interest Area: " << career_interest_area << std::endl;
    std::cout << "Preferred Work Type: " << preferred_work_type << std::endl;
    std::cout << "Creative Interest: " << creative_interest << std::endl;
    std::cout << "Research Interest: " << research_interest << std::endl;
    std::cout << "Business Interest: " << business_interest << std::endl;
    std::cout << "Passion Intensity Score: " << passion_intensity_score << "/10" << std::endl;

    std::cout << "Hobbies (" << hobbies.size() << "): ";
    for (const auto& hobby : hobbies) {
        std::cout << hobby << "; ";
    }
    std::cout << std::endl;
    std::cout << "==========================================" << std::endl;
}