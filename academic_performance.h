#ifndef ACADEMIC_PERFORMANCE_H
#define ACADEMIC_PERFORMANCE_H

#include "user_base.h"
#include <string>
#include <vector>
#include <sstream>

template<typename T>
class AcademicPerformance : public UserBase {
private:
    T gpa;
    T marks_percentage;
    std::string favorite_subjects;
    std::string weak_subjects;
    std::vector<std::string> certifications;
    std::vector<std::string> academic_projects;

protected:
    void validate() const override;

public:
    AcademicPerformance();
    AcademicPerformance(int id, const std::string& n, T g, T m,
        const std::string& fav, const std::string& weak);

    // Getters
    T getGpa() const;
    T getMarksPercentage() const;
    std::string getFavoriteSubjects() const;
    std::string getWeakSubjects() const;
    std::vector<std::string> getCertifications() const;
    std::vector<std::string> getAcademicProjects() const;

    // Setters with validation
    void setGpa(T g);
    void setMarksPercentage(T m);
    void setFavoriteSubjects(const std::string& fav);
    void setWeakSubjects(const std::string& weak);
    void addCertification(const std::string& cert);
    void addAcademicProject(const std::string& project);

    // Additional functionality
    std::string getPerformanceLevel() const;
    T calculateWeightedScore() const;

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

// Template implementation (must be in header or included at the end)
template<typename T>
AcademicPerformance<T>::AcademicPerformance() : UserBase(), gpa(0), marks_percentage(0) {}

template<typename T>
AcademicPerformance<T>::AcademicPerformance(int id, const std::string& n, T g, T m,
    const std::string& fav, const std::string& weak)
    : UserBase(id, n), gpa(g), marks_percentage(m), favorite_subjects(fav), weak_subjects(weak) {
    try {
        validate();
    }
    catch (const std::exception& e) {
        throw;
    }
}

template<typename T>
void AcademicPerformance<T>::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");

    if constexpr (std::is_same_v<T, double> || std::is_same_v<T, float>) {
        if (gpa < 0.0 || gpa > 4.0) throw InvalidGPASException(gpa);
        if (marks_percentage < 0.0 || marks_percentage > 100.0)
            throw InvalidScoreException("Marks Percentage", marks_percentage);
    }

    if (favorite_subjects.empty()) throw EmptyFieldException("Favorite Subjects");
    if (weak_subjects.empty()) throw EmptyFieldException("Weak Subjects");
}

template<typename T>
T AcademicPerformance<T>::getGpa() const { return gpa; }

template<typename T>
T AcademicPerformance<T>::getMarksPercentage() const { return marks_percentage; }

template<typename T>
std::string AcademicPerformance<T>::getFavoriteSubjects() const { return favorite_subjects; }

template<typename T>
std::string AcademicPerformance<T>::getWeakSubjects() const { return weak_subjects; }

template<typename T>
std::vector<std::string> AcademicPerformance<T>::getCertifications() const { return certifications; }

template<typename T>
std::vector<std::string> AcademicPerformance<T>::getAcademicProjects() const { return academic_projects; }

template<typename T>
void AcademicPerformance<T>::setGpa(T g) {
    if constexpr (std::is_same_v<T, double> || std::is_same_v<T, float>) {
        if (g < 0.0 || g > 4.0) throw InvalidGPASException(g);
    }
    gpa = g;
    updateLastModified();
}

template<typename T>
void AcademicPerformance<T>::setMarksPercentage(T m) {
    if constexpr (std::is_same_v<T, double> || std::is_same_v<T, float>) {
        if (m < 0.0 || m > 100.0) throw InvalidScoreException("Marks Percentage", m);
    }
    marks_percentage = m;
    updateLastModified();
}

template<typename T>
void AcademicPerformance<T>::setFavoriteSubjects(const std::string& fav) {
    if (fav.empty()) throw EmptyFieldException("Favorite Subjects");
    favorite_subjects = fav;
    updateLastModified();
}

template<typename T>
void AcademicPerformance<T>::setWeakSubjects(const std::string& weak) {
    if (weak.empty()) throw EmptyFieldException("Weak Subjects");
    weak_subjects = weak;
    updateLastModified();
}

template<typename T>
void AcademicPerformance<T>::addCertification(const std::string& cert) {
    if (cert.empty()) throw EmptyFieldException("Certification");
    certifications.push_back(cert);
    updateLastModified();
}

template<typename T>
void AcademicPerformance<T>::addAcademicProject(const std::string& project) {
    if (project.empty()) throw EmptyFieldException("Academic Project");
    academic_projects.push_back(project);
    updateLastModified();
}

template<typename T>
std::string AcademicPerformance<T>::getPerformanceLevel() const {
    if constexpr (std::is_same_v<T, double> || std::is_same_v<T, float>) {
        if (gpa >= 3.5) return "Excellent";
        else if (gpa >= 3.0) return "Good";
        else if (gpa >= 2.5) return "Average";
        else return "Below Average";
    }
    return "Not Available";
}

template<typename T>
T AcademicPerformance<T>::calculateWeightedScore() const {
    if constexpr (std::is_same_v<T, double> || std::is_same_v<T, float>) {
        return (gpa * 25 + marks_percentage * 0.25 + certifications.size() * 5);
    }
    return 0;
}

template<typename T>
void AcademicPerformance<T>::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");
        validate();

        file << "ACADEMIC_PERFORMANCE\n";
        file << user_id << "\n" << name << "\n" << gpa << "\n" << marks_percentage << "\n"
            << favorite_subjects << "\n" << weak_subjects << "\n";

        // Save certifications
        file << certifications.size() << "\n";
        for (const auto& cert : certifications) {
            file << cert << "\n";
        }

        // Save projects
        file << academic_projects.size() << "\n";
        for (const auto& project : academic_projects) {
            file << project << "\n";
        }
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save academic performance failed: " + std::string(e.what()));
    }
}

template<typename T>
void AcademicPerformance<T>::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        file >> gpa >> marks_percentage;
        file.ignore();
        std::getline(file, favorite_subjects);
        std::getline(file, weak_subjects);

        // Load certifications
        int certCount;
        file >> certCount;
        file.ignore();
        certifications.clear();
        for (int i = 0; i < certCount; i++) {
            std::string cert;
            std::getline(file, cert);
            certifications.push_back(cert);
        }

        // Load projects
        int projCount;
        file >> projCount;
        file.ignore();
        academic_projects.clear();
        for (int i = 0; i < projCount; i++) {
            std::string project;
            std::getline(file, project);
            academic_projects.push_back(project);
        }

        if (file.fail()) {
            throw DataCorruptedException("Failed to read academic performance data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load academic performance failed: " + std::string(e.what()));
    }
}

template<typename T>
void AcademicPerformance<T>::display() const {
    std::cout << "===== Academic Performance =====" << std::endl;
    std::cout << static_cast<const UserBase&>(*this) << std::endl;
    std::cout << "GPA: " << gpa << std::endl;
    std::cout << "Marks Percentage: " << marks_percentage << "%" << std::endl;
    std::cout << "Performance Level: " << getPerformanceLevel() << std::endl;
    std::cout << "Favorite Subjects: " << favorite_subjects << std::endl;
    std::cout << "Weak Subjects: " << weak_subjects << std::endl;

    std::cout << "Certifications (" << certifications.size() << "): ";
    for (const auto& cert : certifications) {
        std::cout << cert << "; ";
    }
    std::cout << std::endl;

    std::cout << "Academic Projects (" << academic_projects.size() << "): ";
    for (const auto& proj : academic_projects) {
        std::cout << proj << "; ";
    }
    std::cout << std::endl;
    std::cout << "================================" << std::endl;
}

#endif