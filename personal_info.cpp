#include "personal_info.h"

PersonalInfo::PersonalInfo() : UserBase(), age(0) {}

PersonalInfo::PersonalInfo(int id, const std::string& n, int a, const std::string& g,
    const std::string& loc, const std::string& edu, const std::string& field)
    : UserBase(id, n), age(a), gender(g), location(loc), education_level(edu), field_of_study(field) {
    validate();
}

PersonalInfo::PersonalInfo(const PersonalInfo& other)
    : UserBase(other.getUserId(), other.getName()),
    age(other.age), gender(other.gender), location(other.location),
    education_level(other.education_level), field_of_study(other.field_of_study) {
    validate();
}

PersonalInfo& PersonalInfo::operator=(const PersonalInfo& other) {
    if (this != &other) {
        user_id = other.user_id;
        name = other.name;
        age = other.age;
        gender = other.gender;
        location = other.location;
        education_level = other.education_level;
        field_of_study = other.field_of_study;
        created_date = other.created_date;
        last_modified = other.last_modified;
    }
    return *this;
}

void PersonalInfo::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (age < 16 || age > 100) throw InvalidAgeException(age);
    if (gender.empty()) throw EmptyFieldException("Gender");
    if (location.empty()) throw EmptyFieldException("Location");
    if (education_level.empty()) throw EmptyFieldException("Education Level");
    if (field_of_study.empty()) throw EmptyFieldException("Field of Study");
}

int PersonalInfo::getAge() const { return age; }
std::string PersonalInfo::getGender() const { return gender; }
std::string PersonalInfo::getLocation() const { return location; }
std::string PersonalInfo::getEducationLevel() const { return education_level; }
std::string PersonalInfo::getFieldOfStudy() const { return field_of_study; }

void PersonalInfo::setAge(int a) {
    if (a < 16 || a > 100) throw InvalidAgeException(a);
    age = a;
    updateLastModified();
}

void PersonalInfo::setGender(const std::string& g) {
    if (g.empty()) throw EmptyFieldException("Gender");
    gender = g;
    updateLastModified();
}

void PersonalInfo::setLocation(const std::string& loc) {
    if (loc.empty()) throw EmptyFieldException("Location");
    location = loc;
    updateLastModified();
}

void PersonalInfo::setEducationLevel(const std::string& edu) {
    if (edu.empty()) throw EmptyFieldException("Education Level");
    education_level = edu;
    updateLastModified();
}

void PersonalInfo::setFieldOfStudy(const std::string& field) {
    if (field.empty()) throw EmptyFieldException("Field of Study");
    field_of_study = field;
    updateLastModified();
}

void PersonalInfo::saveToFile(std::ofstream& file) const {
    if (!file.is_open()) {
        throw FileOperationException("Cannot save - file not open");
    }
    validate();
    file << "PERSONAL_INFO\n";
    file << user_id << "\n" << name << "\n" << age << "\n" << gender << "\n"
        << location << "\n" << education_level << "\n" << field_of_study << "\n";
}

void PersonalInfo::loadFromFile(std::ifstream& file) {
    if (!file.is_open()) {
        throw FileOperationException("Cannot load - file not open");
    }
    file >> user_id;
    file.ignore();
    std::getline(file, name);
    file >> age;
    file.ignore();
    std::getline(file, gender);
    std::getline(file, location);
    std::getline(file, education_level);
    std::getline(file, field_of_study);

    if (file.fail()) {
        throw DataCorruptedException("Failed to read personal info data");
    }
    validate();
}

void PersonalInfo::display() const {
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream& os, const PersonalInfo& info) {
    os << "===== Personal Information =====\n"
        << "User ID: " << info.getUserId() << "\n"
        << "Name: " << info.getName() << "\n"
        << "Age: " << info.getAge() << "\n"
        << "Gender: " << info.getGender() << "\n"
        << "Location: " << info.getLocation() << "\n"
        << "Education Level: " << info.getEducationLevel() << "\n"
        << "Field of Study: " << info.getFieldOfStudy() << "\n"
        << "================================";
    return os;
}