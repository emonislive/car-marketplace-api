#pragma once

#include <optional>

#include "Database.h"
#include "User.h"

class UserRepository
{
public:
    UserRepository(Database &database);
    bool creatUser(const User &user);
    bool usernameExists(const std::string &username);
    std::optional<User> getUserByUsername(const std::string &username);
private:
    Database &database;
};