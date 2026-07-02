#include <iostream>
#include <CLI/CLI11.hpp>
#include <note/cmd/subcommands.h>

int main(int argc, char **argv)
{
    CLI::App note_;
    SubCommands note_subcommands_(&note_);

    CLI11_PARSE(note_, argc, argv);
    try {
        note_subcommands_.Execute();
    } catch (std::exception &e) {
        std::cout << "error: " << e.what() << std::endl;
    }

    return 0;
}
