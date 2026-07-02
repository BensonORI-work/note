#pragma once

#include <string>
#include <vector>
#include <CLI/CLI11.hpp>
#include <json/json.hpp>

using json = nlohmann::json;

void ListAllLetters();
void SearchLetters(std::vector<std::string>);
