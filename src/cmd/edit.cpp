#include <iostream>
#include <fstream>
#include <string>
#include <json/json.hpp>
#include <note/path.h>
#include <note/letter.h>
#include <note/cmd/edit.h>

void EditLetters(std::vector<std::string> edit_letters)
{
    std::string tmp_path = GetTmpPath();
    std::string dict_path = GetDictPath();

    const char* editor = std::getenv("EDITOR");
    if (!editor) editor = "vi";
    std::string cmd = std::string(editor) + " " + tmp_path;

    LetterContent edit_letter_content;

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

    for (const auto &edit_letter : edit_letters)
    {
        if (!j.contains(edit_letter)) throw std::invalid_argument("Invalid argument");

        //輸出內容至暫存文件
        std::ofstream out_file_tmp(tmp_path);
        if (!out_file_tmp.is_open()) throw std::runtime_error("Tmp file open failed");

        out_file_tmp << "\n在第一行輸入愈編輯內容的編號\n";
        int i = 1;
        for (const auto &entry : j[edit_letter])
        {
            out_file_tmp << i << "\n";
            out_file_tmp << "|-" << entry["part of speech"] << "\n";
            out_file_tmp << "|-" << entry["meaning"] << "\n";
            out_file_tmp << "|-" << entry["V-ed"] << "\n";
            out_file_tmp << "|-" << entry["P.P."] << "\n";
            out_file_tmp << "--" << entry["example"] << "\n";
            i++;
        }
        out_file_tmp.close();

        //編輯暫存文件
        std::system(cmd.c_str());

        std::ifstream in_file_tmp(tmp_path);
        if(!in_file_tmp.is_open()) throw std::runtime_error("Tmp file open failed");

        int index;
        if(!(in_file_tmp >> index)) throw std::invalid_argument("Invalid argument");
        index--;

        edit_letter_content.letter = edit_letter;
        edit_letter_content.part_of_speech = j[edit_letter][index]["part of speech"];
        edit_letter_content.meaning = j[edit_letter][index]["meaning"];
        edit_letter_content.example = j[edit_letter][index]["example"];
        edit_letter_content.v_ed = j[edit_letter][index]["V-ed"];
        edit_letter_content.p_p = j[edit_letter][index]["P.P."];

        in_file_tmp.close();

        //更改暫存文件為編輯狀態
        out_file_tmp.open(tmp_path);
        if (!out_file_tmp.is_open()) throw std::runtime_error("Tmp file failed to open");
        out_file_tmp << "#不要亂改下面原有的字\n";
        out_file_tmp << "#動詞三態不用，用NONE替代\n\n";
        out_file_tmp 
            << "letter: " << edit_letter_content.letter 
            << "\npart of speech: " << edit_letter_content.part_of_speech
            << "\nmeaning: " << edit_letter_content.meaning
            << "\nexample: " << edit_letter_content.example
            << "\nV-ed: " << edit_letter_content.v_ed
            << "\nP.P.: " << edit_letter_content.p_p;
        out_file_tmp.close();
    
        //編輯暫存文件
        std::system(cmd.c_str());

        //讀取暫存文件內容
        in_file_tmp.open(tmp_path);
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
                if (key == "letter") edit_letter_content.letter = value;
                else if (key == "part of speech") edit_letter_content.part_of_speech = value;
                else if (key == "meaning") edit_letter_content.meaning = value;
                else if (key == "example") edit_letter_content.example = value;
                else if (key == "V-ed") edit_letter_content.v_ed = value;
                else if (key == "P.P.") edit_letter_content.p_p = value;
                else throw std::invalid_argument("Invalid argument");
            }
            else throw std::invalid_argument("Invalid argument");
        }
        if (edit_letter_content.letter != edit_letter) throw std::invalid_argument("Invalid argument");
        in_file_tmp.close();

        j[edit_letter][index]["part of speech"] = edit_letter_content.part_of_speech;
        j[edit_letter][index]["meaning"] = edit_letter_content.meaning;
        j[edit_letter][index]["example"] = edit_letter_content.example;
        j[edit_letter][index]["V-ed"] = edit_letter_content.v_ed;
        j[edit_letter][index]["P.P."] = edit_letter_content.p_p;
    }

    //輸出至字典
    std::ofstream out_file_dict(dict_path);
    if (!out_file_dict.is_open()) throw std::runtime_error("Tmp file open failed");
    out_file_dict << j.dump(4);
    out_file_dict.close();

    return;
}

void RemoveLetters(std::vector<std::string> remove_letters)
{
    std::string tmp_path = GetTmpPath();
    std::string dict_path = GetDictPath();

    const char* editor = std::getenv("EDITOR");
    if (!editor) editor = "vi";
    std::string cmd = std::string(editor) + " " + tmp_path;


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

    for (const auto &remove_letter : remove_letters)
    {
        if (!j.contains(remove_letter)) throw std::invalid_argument("Invalid argument");

        //輸出內容至暫存文件
        std::ofstream out_file_tmp(tmp_path);
        if (!out_file_tmp.is_open()) throw std::runtime_error("Tmp file open failed");

        out_file_tmp << "\n在第一行輸入要刪除內容的編號\n";
        int i = 1;
        for (const auto &entry : j[remove_letter])
        {
            out_file_tmp << i << "\n";
            out_file_tmp << "|-" << entry["part of speech"] << "\n";
            out_file_tmp << "|-" << entry["meaning"] << "\n";
            out_file_tmp << "|-" << entry["V-ed"] << "\n";
            out_file_tmp << "|-" << entry["P.P."] << "\n";
            out_file_tmp << "--" << entry["example"] << "\n";
            i++;
        }
        out_file_tmp.close();

        //編輯暫存文件
        std::system(cmd.c_str());

        std::ifstream in_file_tmp(tmp_path);
        if(!in_file_tmp.is_open()) throw std::runtime_error("Tmp file open failed");

        int index;
        if(!(in_file_tmp >> index)) throw std::invalid_argument("Invalid argument");
        index--;
        in_file_tmp.close();

        //刪除單字
        j[remove_letter].erase(j[remove_letter].begin() + index);
        if (j[remove_letter].empty()) j.erase(remove_letter);
    }

    //輸出至字典
    std::ofstream out_file_dict(dict_path);
    if (!out_file_dict.is_open()) throw std::runtime_error("Tmp file open failed");
    out_file_dict << j.dump(4);
    out_file_dict.close();

    return;
}

