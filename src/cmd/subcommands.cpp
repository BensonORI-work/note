#include <stdexcept>
#include <CLI/CLI11.hpp>
#include <note/cmd/add.h>
#include <note/cmd/list.h>
#include <note/cmd/edit.h>
#include <note/cmd/quiz.h>
#include <note/cmd/subcommands.h>

/*----------Add----------*/
AddOptions::AddOptions(CLI::App *add) : add_(add)
{
    add_letters_ = add_->add_option("letters", letters, "Letters you want to add")->expected(0, -1);
}

void AddOptions::Execute()
{
    if (*add_letters_) AddLetters(letters);
    else throw std::invalid_argument("Invalid argument");
    return;
}

/*----------List----------*/
ListOptions::ListOptions(CLI::App *list) : list_(list)
{
    list_all_letters_ = list_->add_flag("-a,--all", flag, "List all letters");
    search_letters_ = list_->add_option("-s,--search", letters, "Search letters");
}

void ListOptions::Execute()
{
    if (*search_letters_) SearchLetters(letters);
    else ListAllLetters();
    return;
}

/*----------edit----------*/
EditOptions::EditOptions(CLI::App *edit) : edit_(edit)
{
    edit_letters_ = edit_->add_option("letters", letters, "Edit letters")->expected(0, -1);
    remove_letters_ = edit_->add_option("-r,--remove", letters, "Remove letters");
}

void EditOptions::Execute()
{
    if (*edit_letters_) EditLetters(letters);
    else if (*remove_letters_) RemoveLetters(letters);
    else throw std::invalid_argument("Invalid argument");
    return;
}

/*----------Quiz----------*/
QuizOptions::QuizOptions(CLI::App *quiz) : quiz_(quiz)
{
    quiz_vocabulary_ = quiz_->add_flag("-v,--vocabulary", flag, "Vocabulary quiz");
}

void QuizOptions::Execute()
{
    QuizVocabulary();
    return;
}

/*----------main Subcommand----------*/
SubCommands::SubCommands(CLI::App *note) : note_(note)
{
    add_ = note_->add_subcommand("add", "Add letters");
    list_ = note_->add_subcommand("list", "List letters");
    edit_ = note_->add_subcommand("edit", "Edit letters");
    quiz_ = note_->add_subcommand("quiz", "Take a quiz");

    add_options_ = new AddOptions(add_);
    list_options_ = new ListOptions(list_);
    edit_options_ = new EditOptions(edit_);
    quiz_options_ = new QuizOptions(quiz_);
}

SubCommands::~SubCommands()
{
    delete add_options_;
    delete list_options_;
    delete edit_options_;
    delete quiz_options_;
}

void SubCommands::Execute()
{
    if (*add_) add_options_->Execute();
    else if (*list_) list_options_->Execute();
    else if (*edit_) edit_options_->Execute();
    else if (*quiz_) quiz_options_->Execute();
    else throw std::invalid_argument("Invalid argument");
    return;
}
