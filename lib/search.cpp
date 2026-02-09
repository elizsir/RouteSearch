#include <iostream>
#include <string>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

class Search{
public:
    Search(std::string input_date, std::string input_new_date, std::string input_from, std::string input_to){
        this->date = input_date;
        this->from = input_from;
        this->to = input_to;
        this->new_date = input_new_date;
    }

    void Find(){
        std::string filename = Filename();

        if (std::filesystem::exists(filename)) {
            std::ifstream inFile(filename);
            nlohmann::json jsonData;
            inFile >> jsonData;

            if (!jsonData.empty()) {
                std::string line;
                std::ifstream data("../cash/data.txt");
                std::vector<std::string> lines;

                while (std::getline(data, line)) {
                    if ((std::time(nullptr) - std::stoll(line.substr(32))) < 60 * 60) {
                        if (line.substr(0, 31) == filename){
                            return;
                        }
                        lines.push_back(line);
                    } else {
                        std::filesystem::remove(line.substr(0, 31));
                    }
                }

                std::ofstream outData("../cash/data.txt", std::ios::trunc);
                for (int i = 0; i < lines.size(); ++i) {
                    outData << lines[i] << std::endl;
                }
            }
        }

    

        cpr::Response r = cpr::Get(cpr::Url{"https://api.rasp.yandex.net/v3.0/search/"},
            cpr::Parameters{
              {"apikey", this->GetApikey()}, 
              {"from", this->from},
              {"to", this->to},
              {"format", "json"},
              {"lang", "ru_RU"},
              {"date", this->new_date},
              {"transfers", "true"}
          });
        nlohmann::json jsonData = nlohmann::json::parse(r.text);
        std::vector<nlohmann::json> filteredRoutes;
        std::ofstream out(filename);
        std::ofstream outData("../cash/data.txt", std::ios::app);
        outData << filename << " " << std::time(nullptr) << std::endl;

        for (auto segment : jsonData["segments"]) {
            if (!segment.contains("transfers") || segment["transfers"].size() <= 1) {
                filteredRoutes.push_back(segment);
            }
        }
        nlohmann::json jsonResult = filteredRoutes;

        out << jsonResult.dump(4);
    }

private:
    std::string new_date;
    std::string date;
    std:: string from;
    std::string to;

    std::string Filename(){
        return ("../cash/" + this->from + "_" + this->to + "_" + new_date + ".json");
    }

    std::string GetApikey(){
        std::ifstream read("../apikey.txt");
        std::string apikey;
        std::getline(read, apikey);
        return apikey;
    }
};
