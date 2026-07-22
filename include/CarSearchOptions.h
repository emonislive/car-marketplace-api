#pragma once

#include <optional>
#include <string>

struct CarSearchOptions
{
    std::optional<std::string> type;
    std::optional<int> seller_id;
    std::optional<double> min_price;
    std::optional<double> max_price;
    std::string sort = "id";
    bool descending = false;
    int page = 1;
    int limit = 20;
};