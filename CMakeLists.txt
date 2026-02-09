cmake_minimum_required(VERSION 3.10)
project(labwork6)

add_executable(${PROJECT_NAME} main.cpp lib/date.cpp lib/search.cpp lib/printer.cpp)

include(FetchContent)
FetchContent_Declare(cpr GIT_REPOSITORY https://github.com/libcpr/cpr.git
                         GIT_TAG c8a803c0308d40267278bab296c7d098f5db30a8)
FetchContent_MakeAvailable(cpr)
target_link_libraries(labwork6 PRIVATE cpr::cpr)


FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)

target_link_libraries(labwork6 PRIVATE nlohmann_json::nlohmann_json)

