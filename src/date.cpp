#include <string>
#include <sstream>
#include <chrono>
#include <note/date.h>

std::chrono::year_month_day CurrentDate()
{
    // Source - https://stackoverflow.com/a/79192099
    // Posted by cpplearner, modified by community. See post 'Timeline' for change history
    // Retrieved 2026-04-12, License - CC BY-SA 4.0
    const auto now = std::chrono::system_clock::now();
    const auto local_now = std::chrono::current_zone()->to_local(now);
    const std::chrono::year_month_day ymd{ std::chrono::floor<std::chrono::days>(local_now) };
    return ymd;
}

//string -> ymd
std::chrono::year_month_day ParseDate(const std::string &date_str)
{
    std::istringstream iss(date_str);
    std::chrono::year_month_day ymd;

    std::chrono::from_stream(iss, "%Y-%m-%d", ymd);

    return ymd;
}
