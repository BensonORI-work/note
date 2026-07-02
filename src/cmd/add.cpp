#include <fstream>
#include <stdexcept>
#include <vector>
#include <string>
#include <cstdlib>
#include <format>
#include <json/json.hpp>
#include <note/path.h>
#include <note/letter.h>
#include <note/date.h>
#include <note/cmd/add.h>

void AddLetters(std::vector<std::string> add_letters)
{
    std::string tmp_path = GetTmpPath();
    std::string dict_path = GetDictPath();

    //讀取json文件
    json j;
    std::ifstream in_file_dict(dict_path);
    if (in_file_dict.is_open() && in_file_dict.peek() != std::ifstream::traits_type::eof())
        in_file_dict >> j;
    in_file_dict.close();

    if (add_letters.empty()) add_letters.push_back("");
    LetterContent new_letter;

    for (const auto &add_letter : add_letters)
    {
        //創造暫存文件
        std::ofstream out_file_tmp(tmp_path);
        if (!out_file_tmp.is_open()) throw std::runtime_error("Tmp file failed to open");
        out_file_tmp << "#不要亂改下面原有的字\n";
        out_file_tmp << "#動詞三態不用，用NONE替代\n\n";
        out_file_tmp << "letter: " << add_letter << "\n" << "part of speech: \n" << "meaning: \n" << "example: \n" << "V-ed: NONE\n" << "P.P.: NONE\n";
        out_file_tmp.close();
    
        //編輯暫存文件
        const char* editor = std::getenv("EDITOR");
        if (!editor) editor = "vi";

        std::string cmd = std::string(editor) + " " + tmp_path;
        std::system(cmd.c_str());

        //讀取暫存文件內容
        std::ifstream in_file_tmp(tmp_path);
        if (!in_file_tmp.is_open()) throw std::runtime_error("Tmp file failed to open");
        std::string line;
        while (std::getline(in_file_tmp, line))
        {
            if (line.empty()) continue;
            if (line[0] == '#') continue;
            auto pos = line.find(':');
            if (pos == std::string::npos) continue;

            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            value.erase(0, value.find_first_not_of(" "));

            if (!(key.empty() || value.empty()))
            {
                if (key == "letter") new_letter.letter = value;
                else if (key == "part of speech") new_letter.part_of_speech = value;
                else if (key == "meaning") new_letter.meaning = value;
                else if (key == "example") new_letter.example = value;
                else if (key == "V-ed") new_letter.v_ed = value;
                else if (key == "P.P.") new_letter.p_p = value;
                else throw std::invalid_argument("Invalid argument");
            }
            else throw std::invalid_argument("Invalid argument");
        }
        if (new_letter.letter.empty()) throw std::invalid_argument("Invalid argument");
        in_file_tmp.close();

        //讀取現在時間
        std::string next_quiz_date = std::format("{}", CurrentDate());

        if (!j.contains(new_letter.letter)) j[new_letter.letter] = json::array();
        j[new_letter.letter].push_back
        ({
            {"part of speech", new_letter.part_of_speech},
            {"V-ed", new_letter.v_ed},
            {"P.P.", new_letter.p_p},
            {"meaning", new_letter.meaning},
            {"example", new_letter.example},
            {"repetitions", 0},
            {"previous ease factor", 2.5},
            {"previous interval", 0},
            {"next quiz date", next_quiz_date},
        });
    }

    //輸出至json文件
    std::ofstream out_file_dict(dict_path);
    if (!out_file_dict.is_open()) throw std::runtime_error("Tmp file failed to open");
    out_file_dict << j.dump(4);
    out_file_dict.close();

    return;
}

