#include <iostream>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <string>
#include <json/json.h>
#include <note/path.h>
#include <note/cmd/list.h>

//列出所有單字
void ListAllLetters()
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

    //遍歷字典
    for (const auto &[letter, entries] : j.items())
    {
        std::cout << letter << "\n";
        int i = 1;
        for (const auto &entry : entries)
        {
            std::cout << i << "\n";
            std::cout << "|-" << entry["part of speech"] << "\n";
            std::cout << "|-" << entry["meaning"] << "\n";
            std::cout << "|-" << entry["V-ed"] << "\n";
            std::cout << "|-" << entry["P.P."] << "\n";
            std::cout << "--" << entry["example"] << "\n";
            i++;
        }
        std::cout << std::endl;
    }

    return;
}

//列出搜尋單字
void SearchLetters(std::vector<std::string> search_letters)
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

    //搜尋字典
    for (const auto &search_letter : search_letters)
    {
        if (j.contains(search_letter))
        {
            std::cout << search_letter << "\n";
            int i = 1;
            for (const auto &entry : j[search_letter])
            {
                std::cout << i << "\n";
                std::cout << "|-" << entry["part of speech"] << "\n";
                std::cout << "|-" << entry["meaning"] << "\n";
                std::cout << "|-" << entry["V-ed"] << "\n";
                std::cout << "|-" << entry["P.P."] << "\n";
                std::cout << "--" << entry["example"] << "\n";
                i++;
            }
        }
        else throw std::invalid_argument("Invalid argument");

        std::cout << "\n";
    }

    return;
}
