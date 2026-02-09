#include <iostream>
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>

class Date{
public:
    Date(const std::string& input_date){
        this->date = input_date;
        this->back_date = BackDate(input_date);
        this->new_date = NewDate(date);
        this->back_new_date = NewDate(this->back_date);
    }
    std::string GetDate();
    std::string GetNewDate();
    std::string GetBackDate();
    std::string GetBackNewDate();
private:
    std::string date;
    std::string new_date;
    std::string back_date;
    std::string back_new_date;

    std::time_t ToTimestamp(const std::string& date);
    std::string FromTimestamp(std::time_t date_timestamp);
    std::string NewDate(const std::string& date);
    std::string BackDate(const std::string& date);
};