// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "User.h"

User::User(int id, const std::string& name, const std::string& username, const std::string& password)
    : userID(id), name(name), username(username), password(password) {}

User::~User() {}

int User::getID() const { return userID; }

const std::string& User::getName() const { return name; }

const std::string& User::getUsername() const { return username; }

bool User::checkAccount(const std::string& user, const std::string& pass) const {
    return username == user && password == pass;
}
