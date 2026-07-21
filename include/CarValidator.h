#pragma once

#include "Car.h"
#include <string>

class CarValidator
{
public:
    static std::string validator(const Car &car);
};