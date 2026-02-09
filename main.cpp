#include "lib/date.h"
#include "lib/search.cpp"
#include "lib/printer.cpp"

int main(int argc, char** argv) {
    Date date(argv[1]);
    Search search_front(date.GetDate(), date.GetNewDate(), "c2", "c193");
    Search search_back(date.GetBackDate(), date.GetBackNewDate(), "c193", "c2");
    search_front.Find();
    search_back.Find();
    Printer printer1(date.GetDate(), "Санкт-Петербург - Воронеж", "c2", "c193", date.GetNewDate());
    Printer printer2(date.GetBackDate(), "Воронеж - Санкт-Петербург", "c193", "c2", date.GetBackNewDate());
    printer1.writer();
    printer2.writer();
}