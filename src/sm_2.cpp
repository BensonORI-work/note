#include <cmath>
#include <chrono>
#include <note/date.h>
#include <note/sm_2.h>

SM2Entries::SM2Entries(json &e) :
    repetitions(e["repetitions"].get<int>()),
    prev_interval(e["previous interval"].get<int>()),
    prev_ease_factor(e["previous ease factor"].get<float>()),
    entry(e){}

SM2Entries::~SM2Entries()
{
    entry["repetitions"] = repetitions;
    entry["previous interval"] = prev_interval;
    entry["previous ease factor"] = prev_ease_factor;
}

bool EditEntries(SM2Entries &edited_entries, std::chrono::year_month_day &word_quiz_date, const int &quality)
{
    bool is_correct;
    int new_interval;
    float new_ease_factor;
    if (quality >= 3)
    {
        is_correct = true;
        //計算間隔天數
        if (edited_entries.repetitions == 0) new_interval = 1;
        else if (edited_entries.repetitions == 1) new_interval = 6;
        else new_interval = round(edited_entries.prev_interval * edited_entries.prev_ease_factor);


        //計算重複次數
        edited_entries.repetitions++;

        //計算難易係數
        new_ease_factor = edited_entries.prev_ease_factor + (0.1f - (5 - quality) * (0.08f + (5 - quality ) * 0.02f));
    }
    else
    {
        is_correct = false;
        //計算重複次數
        edited_entries.repetitions = 0;
        
        //計算間隔天數
        new_interval = 1;

        //計算難易係數
        new_ease_factor = (edited_entries.prev_ease_factor < 1.3f) ? 1.3f : edited_entries.prev_ease_factor;
    }

    edited_entries.prev_interval = new_interval;
    edited_entries.prev_ease_factor = new_ease_factor;
    
    //計算下次考試時間
    auto next_quiz_date = std::chrono::sys_days{CurrentDate()} + std::chrono::days{new_interval};
    word_quiz_date = std::chrono::year_month_day{next_quiz_date};

    return is_correct;
}
