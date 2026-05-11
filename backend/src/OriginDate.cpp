//
// Created by ritias on 23.04.2026.
//

#include "../include/OriginDate.h"
#include <string>

OriginDate::OriginDate(int year): year_(year){}
OriginDate::OriginDate() : year_(0){}
OriginDate::~OriginDate() {}
std::string OriginDate::toString() const {
    if (year_ < 0) {
        return std::to_string(-year_) + "г. до н.э.";
    }
    else if (year_ > 0) {
        return std::to_string(year_) + "г. н.э";
    }
    else {
        return "0 г.";
    }
}
std::ostream& operator<<(std::ostream& out, const OriginDate& date) {
     out << "[DEBUG] "; 
    out << date.toString();
    return out;
}