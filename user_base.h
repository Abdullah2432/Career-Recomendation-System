#ifndef USER_BASE_H
#define USER_BASE_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "exceptions.h"

class UserBase {
protected:
    int user_id;
    std::string name;
    std::string created_date;
    std::string last_modified;

    virtual void validate() const = 0; // Pure virtual function

    // Helper to update last modified timestamp
    void updateLastModified();

public:
    UserBase();
    UserBase(int id, const std::string& n);
    virtual ~UserBase() = default;

    // Getters
    int getUserId() const;
    std::string getName() const;
    std::string getCreatedDate() const;
    std::string getLastModified() const;

    // Setters
    void setUserId(int id);
    void setName(const std::string& n);

    // Virtual functions for polymorphism
    virtual void saveToFile(std::ofstream& file) const = 0;
    virtual void loadFromFile(std::ifstream& file) = 0;
    virtual void display() const = 0;

    // Operator overloading
    bool operator==(const UserBase& other) const;
    bool operator<(const UserBase& other) const;

    // Declare operator<< as friend so it can access protected members
    friend std::ostream& operator<<(std::ostream& os, const UserBase& user);
};

// Non-member operator<< declaration
std::ostream& operator<<(std::ostream& os, const UserBase& user);

#endif