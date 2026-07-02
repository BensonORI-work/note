#pragma once

#include <vector>
#include <string>
#include <json/json.hpp>

using json = nlohmann::json;

void EditLetters(std::vector<std::string>);
void RemoveLetters(std::vector<std::string>);
