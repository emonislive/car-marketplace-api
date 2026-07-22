#include "UserValidator.h"

std::string UserValidator::validator(const User &user)
{
    // Username
    if (user.username.empty()) return "Username is required.";
    if (user.username.length() < 3) return "Username must be atleast 3 characters.";
    if (user.username.length() > 30) return "Username cannot exceed 30 characters.";
    
    // Password
    if (user.password.empty()) return "Password is required.";
    if (user.password.length() < 8) return "Password must be atleast 8 characters.";
    

    // Role
    if (user.role.empty()) return "Role is required.";
    if (user.role != "admin" && 
        user.role != "seller" && 
        user.role != "buyer") 
    {
        return "Invalid role.";
    }
    return "";
}