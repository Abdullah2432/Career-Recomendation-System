#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>


class CareerSystemException : public std::runtime_error {
public:
    explicit CareerSystemException(const std::string& message)
        : std::runtime_error(message) {}
};

class InvalidInputException : public CareerSystemException {
public:
    explicit InvalidInputException(const std::string& message)
        : CareerSystemException("Invalid Input: " + message) {}
};

class InvalidAgeException : public InvalidInputException {
public:
    explicit InvalidAgeException(int age)
        : InvalidInputException("Age " + std::to_string(age) +
            " is invalid. Age must be between 16 and 100.") {}
};

class InvalidScoreException : public InvalidInputException {
public:
    explicit InvalidScoreException(const std::string& scoreType, double score)
        : InvalidInputException(scoreType + " score " + std::to_string(score) +
            " is invalid. Score must be between 0 and 100.") {}
};

class InvalidGPASException : public InvalidInputException {
public:
    explicit InvalidGPASException(double gpa)
        : InvalidInputException("GPA " + std::to_string(gpa) +
            " is invalid. GPA must be between 0.0 and 4.0.") {}
};

// File operation exceptions
class FileOperationException : public CareerSystemException {
public:
    explicit FileOperationException(const std::string& message)
        : CareerSystemException("File Operation Error: " + message) {}
};

class FileNotFoundException : public FileOperationException {
public:
    explicit FileNotFoundException(const std::string& filename)
        : FileOperationException("File '" + filename + "' not found.") {}
};

class DataCorruptedException : public FileOperationException {
public:
    explicit DataCorruptedException(const std::string& message)
        : FileOperationException("Data corrupted: " + message) {}
};

// User not found exception
class UserNotFoundException : public CareerSystemException {
public:
    explicit UserNotFoundException(int userId)
        : CareerSystemException("User with ID " + std::to_string(userId) + " not found.") {}
};

// Empty field exception
class EmptyFieldException : public InvalidInputException {
public:
    explicit EmptyFieldException(const std::string& fieldName)
        : InvalidInputException("Field '" + fieldName + "' cannot be empty.") {}
};

// Recommendation exception
class RecommendationException : public CareerSystemException {
public:
    explicit RecommendationException(const std::string& message)
        : CareerSystemException("Recommendation Error: " + message) {}
};

#endif