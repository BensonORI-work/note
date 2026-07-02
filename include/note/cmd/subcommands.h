#pragma once

#include <CLI/CLI11.hpp>
#include <vector>
#include <string>
#include <note/cmd/add.h>
#include <note/cmd/list.h>
#include <note/cmd/edit.h>
#include <note/cmd/quiz.h>

class AddOptions
{
    private:
        CLI::App *add_;
        CLI::Option *add_letters_;
        std::vector<std::string> letters;
    public:
        AddOptions(CLI::App*);
        void Execute();
};

class ListOptions
{
    private:
        CLI::App *list_;
        bool flag;
        CLI::Option *list_all_letters_;
        CLI::Option *search_letters_;
        std::vector<std::string> letters;
    public:
        ListOptions(CLI::App*);
        void Execute();
};

class EditOptions
{
    private:
        CLI::App *edit_;
        CLI::Option *edit_letters_;
        CLI::Option *remove_letters_;
        std::vector<std::string> letters;
    public:
        EditOptions(CLI::App*);
        void Execute();
};

class QuizOptions
{
    private:
        CLI::App *quiz_;
        bool flag;
        CLI::Option *quiz_vocabulary_;
        std::vector<std::string> letters;
    public:
        QuizOptions(CLI::App*);
        void Execute();
};

class SubCommands
{
    private:
        CLI::App *note_;

        CLI::App *add_;
        CLI::App *list_;
        CLI::App *edit_;
        CLI::App *quiz_;

        AddOptions *add_options_;
        ListOptions *list_options_;
        EditOptions *edit_options_;
        QuizOptions *quiz_options_;
    public:
        SubCommands(CLI::App*);
        ~SubCommands();
        void Execute();
};

