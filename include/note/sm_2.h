#pragma once

#include <chrono>
#include <json/json.hpp>

using json = nlohmann::json;

struct SM2Entries
{
    int repetitions;
    int prev_interval;
    float prev_ease_factor;

    json &entry;

    SM2Entries(json &e);
    ~SM2Entries();
};

bool EditEntries(SM2Entries&, std::chrono::year_month_day&, const int&);
