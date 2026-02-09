#include <iostream>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>

class Printer{
public:
    Printer(std::string input_date, std::string input_route, std::string input_from_code, std::string input_to_code, std::string input_new_date){
        this->date = input_date;
        this->route = input_route;
        this->from_code = input_from_code;
        this->to_code = input_to_code;
        this->new_date = input_new_date;
    }

    void writer(){
        std:: cout << std::endl << "Маршруты "<< this->route << " на дату " << this->date << ":" << std::endl << std::endl;
        this->WriteRoute();
    }
private:
    std::string date;
    std::string route;
    std::string from_code;
    std::string to_code;
    std::string new_date;

    void WriteRoute(){
        std::string filename = "../cash/" + this->from_code + "_" + this->to_code + "_" + this->new_date + ".json";
        std::ifstream file(filename);

        nlohmann::json data;
        file >> data;

        for (auto train : data) {
            if (!train["has_transfers"]){
                std::string departure_time = this->date + " " + train["departure"].get<std::string>().substr(11, 5);
                std::string route_number = train["thread"]["number"];
                std::string route = train["thread"]["title"];
                bool has_transfers = train["has_transfers"];
            
                std::string transport_type = train["thread"]["transport_type"].get<std::string>();

                if (transport_type == "train"){
                    std::cout << "Поезд №" << route_number << " (" << route << ")" << std:: endl;
                } else if (transport_type == "plane"){
                    std::cout << "Рейс №" << route_number << " (" << route << ")" << std:: endl;
                } else if (transport_type == "suburban"){
                    std::cout << "Электричка №" << route_number << " (" << route << ")" << std:: endl;
                } else if (transport_type == "bus"){
                    std::cout << "Автобус (" << route << ")" << std:: endl;
                }else if (transport_type == "suburban"){
                    std::cout << "Морской транспорт (" << route << ")" << std:: endl;
                }else if (transport_type == "helicopter"){
                    std::cout << "Вертолет (" << route << ")" << std:: endl;
                }
                std::cout << "Время отправления: " << departure_time << std::endl;

                std::string arrival_time = ArrivalTime(departure_time, train["departure"], train["arrival"]);
                std::cout << "Время прибытия: " << arrival_time << std::endl;

                std::cout << "Пересадки: Нет" << std::endl;
                std::cout << "------------------------------------" << std:: endl;
            } else{
                std::string departure_time = this->date + " " + train["departure"].get<std::string>().substr(11, 5);
                bool has_transfers = train["has_transfers"];

                std::cout << "Маршрут:" << std::endl;

                for (const auto& detail : train["details"]) {
                    if (detail.contains("is_transfer") && detail["is_transfer"].get<bool>()) {
                        continue;
                    }

                    std::string route_number = detail["thread"]["number"].get<std::string>();
                    std::string route = 
                    detail["thread"]["title"].get<std::string>();
                    std::string transport_type = detail["thread"]["transport_type"].get<std::string>();

                    if (transport_type == "train") {
                        std::cout << "Поезд №" << route_number << " (" << route << ")" << std::endl;
                    } else if (transport_type == "plane") {
                        std::cout << "Рейс №" << route_number << " (" << route << ")" << std::endl;
                    } else if (transport_type == "suburban") {
                        std::cout << "Электричка №" << route_number << " (" << route << ")" << std::endl;
                    } else if (transport_type == "bus") {
                        std::cout << "Автобус (" << route << ")" << std::endl;
                    } else if (transport_type == "water") {
                        std::cout << "Морской транспорт (" << route << ")" << std::endl;
                    } else if (transport_type == "helicopter") {
                        std::cout << "Вертолет (" << route << ")" << std::endl;
                    }
                }

                std::cout << "Время отправления: " << departure_time << std::endl;

                std::string arrival_time = ArrivalTime(departure_time, train["departure"], train["arrival"]);
                std::cout << "Время прибытия: " << arrival_time << std::endl;

                std::cout << "Пересадки: Есть" << std::endl;

                if (has_transfers) {
                    std::cout << "Список пересадок:" << std::endl;
                    for (const auto& transfer : train["transfers"]) {
                        std::cout << " - " << transfer["title"].get<std::string>() << std::endl;
                    }
                }

                std::cout << "------------------------------------" << std::endl;
                }
        }
    }

    std::string ArrivalTime(std::string departure_time, std::string departure, std::string arrival) {
        std::tm dep_tm = {};
        std::tm arr_tm = {};
        std::tm dep_input_tm = {};
    
        std::istringstream dep_ss(departure);
        std::istringstream arr_ss(arrival);
        std::istringstream dep_input_ss(departure_time);
    
        dep_ss >> std::get_time(&dep_tm, "%Y-%m-%dT%H:%M:%S");
        arr_ss >> std::get_time(&arr_tm, "%Y-%m-%dT%H:%M:%S");
        dep_input_ss >> std::get_time(&dep_input_tm, "%Y-%m-%d %H:%M");
    
        std::time_t dep_time_t = std::mktime(&dep_tm);
        std::time_t dep_input_t = std::mktime(&dep_input_tm);
        std::time_t arr_time_t = std::mktime(&arr_tm);
    
        std::time_t new_arrival_time_t = dep_input_t + (arr_time_t - dep_time_t);
        std::tm* new_arrival_tm = std::localtime(&new_arrival_time_t);
    
        std::ostringstream result_ss;
        result_ss << std::put_time(new_arrival_tm, "%Y-%m-%d %H:%M");
    
        return result_ss.str();
    }
};
    