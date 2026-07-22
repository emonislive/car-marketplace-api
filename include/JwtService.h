#pragma once

#include <string>

class JwtService
{
public:
    static std::string generateToken(int id, const std::string &username, const std::string &role);
    static bool verifyToken(const std::string &token);
};