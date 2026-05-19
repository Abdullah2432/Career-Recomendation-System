#include "user_base.h"

UserBase::UserBase() : user_id(0) {
    time_t now = time(0);
    char dt[26];
    ctime_s(dt, sizeof(dt), &now);
    created_date = dt;
    // Remove newline character if present
    size_t len = created_date.length();
    if (len > 0 && created_date[len - 1] == '\n') {
        created_date.erase(len - 1);
    }
    last_modified = created_date;
}

UserBase::UserBase(int id, const std::string& n) : user_id(id), name(n) {
    if (name.empty()) {
        throw EmptyFieldException("Name");
    }

    time_t now = time(0);
    char dt[26];
    ctime_s(dt, sizeof(dt), &now);
    created_date = dt;
    // Remove newline character if present
    size_t len = created_date.length();
    if (len > 0 && created_date[len - 1] == '\n') {
        created_date.erase(len - 1);
    }
    last_modified = created_date;
}

int UserBase::getUserId() const { return user_id; }
std::string UserBase::getName() const { return name; }
std::string UserBase::getCreatedDate() const { return created_date; }
std::string UserBase::getLastModified() const { return last_modified; }

void UserBase::setUserId(int id) {
    if (id < 0) {
        throw InvalidInputException("User ID cannot be negative");
    }
    user_id = id;
}

void UserBase::setName(const std::string& n) {
    if (n.empty()) {
        throw EmptyFieldException("Name");
    }
    name = n;
    updateLastModified();
}

void UserBase::updateLastModified() {
    time_t now = time(0);
    char dt[26];
    ctime_s(dt, sizeof(dt), &now);
    last_modified = dt;
    // Remove newline character if present
    size_t len = last_modified.length();
    if (len > 0 && last_modified[len - 1] == '\n') {
        last_modified.erase(len - 1);
    }
}

bool UserBase::operator==(const UserBase& other) const {
    return user_id == other.user_id;
}

bool UserBase::operator<(const UserBase& other) const {
    return user_id < other.user_id;
}

// Friend function can access protected members
std::ostream& operator<<(std::ostream& os, const UserBase& user) {
    os << "User ID: " << user.user_id << "\n"
        << "Name: " << user.name << "\n"
        << "Created: " << user.created_date << "\n"
        << "Last Modified: " << user.last_modified;
    return os;
}