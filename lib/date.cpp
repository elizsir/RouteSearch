#include "date.h"

std::string Date::GetDate(){
    return this->date;
}
    
std::string Date::GetNewDate(){
    return this->new_date;
}

std::string Date::GetBackDate(){
    return this->back_date;
}
    
std::string Date::GetBackNewDate(){
    return this->back_new_date;
}

std::time_t Date::ToTimestamp(const std::string& date) {
    std::tm tm_date = {};
    std::istringstream ss(date);
    ss >> std::get_time(&tm_date, "%Y-%m-%d");
    return std::mktime(&tm_date);
}

std::string Date::FromTimestamp(std::time_t date_timestamp) {
    std::tm* tm_date = std::localtime(&date_timestamp);
    std::ostringstream ss;
    ss << std::put_time(tm_date, "%Y-%m-%d");
    return ss.str();
}

std::string Date::NewDate(const std::string& date) {
    std::time_t now = std::time(nullptr);
    std::time_t min_time = now;
    std::time_t max_time = now + 14 * 24 * 60 * 60;
    
    std::time_t time = ToTimestamp(date);

    while (time < min_time){
        time += 14 * 24 * 60 * 60;
    }
    while (time > max_time){
        time -= 14 * 24 * 60 * 60;
    }

    return FromTimestamp(time);
}
std::string Date::BackDate(const std::string& date) {
    std::time_t time = ToTimestamp(date);
    time += 2 * 24 * 60 * 60;

    return FromTimestamp(time);
}