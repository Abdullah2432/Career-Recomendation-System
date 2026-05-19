#include "data_manager.h"
#include <algorithm>

DataManager::DataManager(const std::string& filename) : data_file(filename) {
    std::ifstream checkFile(data_file);
    if (!checkFile.good()) {
        std::ofstream createFile(data_file);
        if (!createFile) {
            throw FileOperationException("Cannot create data file: " + data_file);
        }
        createFile.close();
    }
    checkFile.close();
}

void DataManager::saveAllData(const PersonalInfo& personal,
    const Skills& skills,
    const AptitudeTest<double>& aptitude,
    const InterestPassion& interest,
    const Personality& personality,
    const CareerPreference& career,
    const Experience& experience,
    const Recommendation& recommendation,
    const MLVariables& ml) {
    std::ofstream file(data_file, std::ios::app);

    if (!file.is_open()) {
        throw FileOperationException("Cannot open file for writing: " + data_file);
    }

    try {
        file << "===USER_DATA_START===\n";
        file << "USER_ID:" << personal.getUserId() << "\n";

        personal.saveToFile(file);
        skills.saveToFile(file);
        aptitude.saveToFile(file);
        interest.saveToFile(file);
        personality.saveToFile(file);
        career.saveToFile(file);
        experience.saveToFile(file);
        recommendation.saveToFile(file);
        ml.saveToFile(file);

        file << "===USER_DATA_END===\n";

        if (file.fail()) {
            throw FileOperationException("Failed to write data to file");
        }
    }
    catch (...) {
        file.close();
        throw;
    }
    file.close();
}

bool DataManager::loadAllData(PersonalInfo& personal,
    Skills& skills,
    AptitudeTest<double>& aptitude,
    InterestPassion& interest,
    Personality& personality,
    CareerPreference& career,
    Experience& experience,
    Recommendation& recommendation,
    MLVariables& ml) {
    std::ifstream file(data_file);

    if (!file.is_open()) {
        throw FileNotFoundException(data_file);
    }

    std::string line;
    bool dataFound = false;

    while (std::getline(file, line)) {
        if (line == "===USER_DATA_START===") {
            std::getline(file, line);
            int userId = std::stoi(line.substr(8)); // Remove "USER_ID:"

            if (userId == personal.getUserId()) {
                std::string section;
                while (std::getline(file, line)) {
                    if (line == "===USER_DATA_END===") {
                        dataFound = true;
                        break;
                    }

                    if (line == "PERSONAL_INFO") personal.loadFromFile(file);
                    else if (line == "SKILLS") skills.loadFromFile(file);
                    else if (line == "APTITUDE_TEST") aptitude.loadFromFile(file);
                    else if (line == "INTEREST_PASSION") interest.loadFromFile(file);
                    else if (line == "PERSONALITY") personality.loadFromFile(file);
                    else if (line == "CAREER_PREFERENCE") career.loadFromFile(file);
                    else if (line == "EXPERIENCE") experience.loadFromFile(file);
                    else if (line == "RECOMMENDATION") recommendation.loadFromFile(file);
                    else if (line == "ML_VARIABLES") ml.loadFromFile(file);
                }
                if (dataFound) break;
            }
            else {
                while (std::getline(file, line)) {
                    if (line == "===USER_DATA_END===") break;
                }
            }
        }
    }

    file.close();

    if (!dataFound) {
        throw UserNotFoundException(personal.getUserId());
    }

    return true;
}

void DataManager::deleteUserData(int userId) {
    std::ifstream inFile(data_file);
    if (!inFile.is_open()) {
        throw FileNotFoundException(data_file);
    }

    std::string tempFile = data_file + ".tmp";
    std::ofstream outFile(tempFile);
    if (!outFile.is_open()) {
        throw FileOperationException("Cannot create temporary file");
    }

    std::string line;
    bool skipUser = false;
    bool userFound = false;

    while (std::getline(inFile, line)) {
        if (line == "===USER_DATA_START===") {
            std::string nextLine;
            std::getline(inFile, nextLine);
            int id = std::stoi(nextLine.substr(8));

            if (id == userId) {
                skipUser = true;
                userFound = true;
            }
            else {
                outFile << line << "\n" << nextLine << "\n";
            }
        }
        else if (line == "===USER_DATA_END===") {
            if (skipUser) {
                skipUser = false;
            }
            else {
                outFile << line << "\n";
            }
        }
        else if (!skipUser) {
            outFile << line << "\n";
        }
    }

    inFile.close();
    outFile.close();

    if (!userFound) {
        std::remove(tempFile.c_str());
        throw UserNotFoundException(userId);
    }

    std::remove(data_file.c_str());
    std::rename(tempFile.c_str(), data_file.c_str());
}

bool DataManager::userExists(int userId) const {
    std::ifstream file(data_file);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        if (line.find("USER_ID:" + std::to_string(userId)) != std::string::npos) {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

void DataManager::backupData(const std::string& backupFile) const {
    std::ifstream source(data_file, std::ios::binary);
    if (!source.is_open()) {
        throw FileNotFoundException(data_file);
    }

    std::ofstream dest(backupFile, std::ios::binary);
    if (!dest.is_open()) {
        throw FileOperationException("Cannot create backup file: " + backupFile);
    }

    dest << source.rdbuf();

    source.close();
    dest.close();
}

void DataManager::restoreData(const std::string& backupFile) {
    std::ifstream source(backupFile, std::ios::binary);
    if (!source.is_open()) {
        throw FileNotFoundException(backupFile);
    }

    std::ofstream dest(data_file, std::ios::binary);
    if (!dest.is_open()) {
        throw FileOperationException("Cannot restore to: " + data_file);
    }

    dest << source.rdbuf();

    source.close();
    dest.close();
}

bool DataManager::validateFileIntegrity() const {
    std::ifstream file(data_file);
    if (!file.is_open()) return false;

    int startCount = 0;
    int endCount = 0;
    std::string line;

    while (std::getline(file, line)) {
        if (line == "===USER_DATA_START===") startCount++;
        if (line == "===USER_DATA_END===") endCount++;
    }

    file.close();
    return startCount == endCount;
}

void DataManager::repairCorruptedData() {
    std::ifstream inFile(data_file);
    if (!inFile.is_open()) return;

    std::string tempFile = data_file + ".repaired";
    std::ofstream outFile(tempFile);
    if (!outFile.is_open()) return;

    std::vector<std::string> currentRecord;
    bool inRecord = false;
    std::string line;

    while (std::getline(inFile, line)) {
        if (line == "===USER_DATA_START===") {
            inRecord = true;
            currentRecord.clear();
            currentRecord.push_back(line);
        }
        else if (line == "===USER_DATA_END===") {
            if (inRecord) {
                currentRecord.push_back(line);
                for (const auto& recordLine : currentRecord) {
                    outFile << recordLine << "\n";
                }
                inRecord = false;
            }
        }
        else if (inRecord) {
            currentRecord.push_back(line);
        }
    }

    inFile.close();
    outFile.close();

    std::remove(data_file.c_str());
    std::rename(tempFile.c_str(), data_file.c_str());
}

std::vector<int> DataManager::getAllUserIds() const {
    std::vector<int> userIds;

    std::ifstream file(data_file);
    if (!file.is_open()) return userIds;

    std::string line;
    while (std::getline(file, line)) {
        if (line.find("USER_ID:") != std::string::npos) {
            int id = std::stoi(line.substr(8));
            userIds.push_back(id);
        }
    }

    file.close();
    return userIds;
}

void DataManager::clearAllData() {
    std::ofstream file(data_file, std::ios::trunc);
    if (!file.is_open()) {
        throw FileOperationException("Cannot clear data file");
    }
    file.close();
}