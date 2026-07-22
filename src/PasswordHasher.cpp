#include "PasswordHasher.h"

#include <bcrypt/BCrypt.hpp>

std::string PasswordHasher::hashPassword(const std::string &password)
{
    return BCrypt::generateHash(password);
}

bool PasswordHasher::verifyPassword(const std::string &password, const std::string &hash)
{
    return BCrypt::validatePassword(password, hash);
}