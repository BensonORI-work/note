#include <iostream>
#include <fstream>
#include <format>
#include <string>
#include <vector>
#include <algorithm>
#include <json/json.hpp>
#include <CLI/CLI11.hpp>
#include <note/date.h>
#include <note/path.h>
#include <note/letter.h>
#include <note/sm_2.h>
#include <note/cmd/list.h>
#include <note/cmd/quiz.h>


void QuizVocabulary()
{
    std::string dict_path = GetDictPath();

    //讀取字典
    std::ifstream in_file_dict(dict_path);
    if (!in_file_dict.is_open() || in_file_dict.peek() == std::ifstream::traits_type::eof())
    {
        in_file_dict.close();
        throw std::runtime_error("Dictionary file open failed");
    }

    json j;
    in_file_dict >> j;
    in_file_dict.close();

    //讀取現在日期
    auto current_date = CurrentDate();

    //搜尋過時單字
    //並進行考試和評分
    
    std::vector<std::string> incorrect_letters;
    
    int i = 0;
    for (auto &[letter, entries] : j.items())
    {
        if (i >= 10) break;
        for (auto &entry : entries)
        {
            auto letter_quiz_date = ParseDate(entry["next quiz date"]);
            if (letter_quiz_date <= current_date)
            {
                LetterContent quiz_letter_content;
                quiz_letter_content.letter = letter;
                quiz_letter_content.part_of_speech = entry["part of speech"];
                quiz_letter_content.meaning = entry["meaning"];

                SM2Entries quiz_letter_SM2(entry);

                //開始考試
                std::cout << ++i << ".";
                if (!EditEntries(quiz_letter_SM2, letter_quiz_date, QuizVocabulary(quiz_letter_content)))
                    incorrect_letters.push_back(quiz_letter_content.letter);
                auto s = std::format("{:%Y-%m-%d}", letter_quiz_date);
                entry["next quiz date"] = s;

                break;
            }
        }
    }
    
    //輸出錯誤答案
    SearchLetters(incorrect_letters);

    //修改字典
    std::ofstream out_file_dict(dict_path);
    if (!out_file_dict.is_open()) throw std::runtime_error("Dictionary file open failed");
    out_file_dict << j.dump(4);
    out_file_dict.close();

    return;
}


inline int QuizVocabulary(const LetterContent &quiz_letter)
{
    std::string answer;
    int quality;

    std::string masked_letter = quiz_letter.letter;
    std::string s(quiz_letter.letter.size() - 2, '_');
    masked_letter.replace(1, quiz_letter.letter.size() - 2, s);
    std::cout << masked_letter << " (" << quiz_letter.part_of_speech << ") " << quiz_letter.meaning << std::endl;
    auto start_time = std::chrono::steady_clock::now();
    std::cin >> answer;
    auto total_time = std::chrono::steady_clock::now() - start_time;
    std::cout << "\n";

    //判斷正確率
    double accuracy = EditDistanceAccuracy(answer, quiz_letter.letter);
    
    //評分
    if (accuracy == 1.0)
    {
        if (total_time < std::chrono::seconds(6)) quality = 5;
        else if (total_time < std::chrono::seconds(12)) quality = 4;
        else quality = 3;
    }
    else {
        if (accuracy >= 0.8) quality = 2;
        else if (accuracy >= 0.6) quality = 1;
        else quality = 0;
    }

    return quality;
}


//單字錯誤率
inline double EditDistanceAccuracy(const std::string &a, const std::string &b)
{
    int m = a.size(), n = b.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            dp[i][j] = (a[i-1] == b[j-1])
                ? dp[i-1][j-1] 
                : 1 + std::min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
    int dist = dp[m][n];
    return 1.0 - static_cast<double>(dist) / std::max(m, n);
}
