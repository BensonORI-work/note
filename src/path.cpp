#include <string>
#include <filesystem>
#include <cstdlib>
#include <note/path.h>

std::string GetTmpPath()
{
    return "/tmp/note.txt";
}

std::string GetNoteDir()
{
    const char* home = std::getenv("HOME");
    if (!home) return "";

    std::string dir = std::string(home) + "/.note";
    std::filesystem::create_directories(dir);
    return dir;
}

std::string GetDictPath()
{
    return GetNoteDir() + "/dict.json";
}
