#pragma once

#include "User.h"
#include <string>

class UserValidator
{
public:
    static std::string validator(const User &user);
};