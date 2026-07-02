#pragma once

#include <json/json.hpp>
#include <note/letter.h>
#include <note/sm_2.h>

using json = nlohmann::json;

void QuizVocabulary();
inline int QuizVocabulary(const LetterContent&);

inline double EditDistanceAccuracy(const std::string&, const std::string&);
