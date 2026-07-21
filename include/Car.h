#pragma once

#include <string>

struct Car 
{
    int id = 0;
    int seller_id;
    std::string model_name;
    int release_year;
    std::string type;
    double price;
    int used_years;
    int owner_count;
};

