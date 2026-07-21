#include "CarValidator.h"

std::string CarValidator::validator(const Car &car)
{

    if (car.seller_id <= 0)
        return "Seller ID must be greater than zero.";

    if (car.model_name.empty())
        return "Model name is required.";

    if (car.release_year < 1886)
        return "Invalid release year.";

    if (car.price <= 0)
        return "Price must be greater than zero.";
    
    if (car.used_years < 0)
        return "Used years cannot be negative.";

    if (car.owner_count < 1)
        return "Owner count must be atleast one.";

    if (car.type.empty())
        return "Type is required.";

    return "";
}