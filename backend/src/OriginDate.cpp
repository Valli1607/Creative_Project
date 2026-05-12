//
// Created by ritias on 23.04.2026.
//

#include "../include/OriginDate.h"
#include <string>

OriginDate::OriginDate(int year): year_(year){}
OriginDate::OriginDate() : year_(0){}
OriginDate::~OriginDate() {}
std::string OriginDate::getYear() const {
    if (year_ < 0) {
        return std::to_string(-year_) + u8"г. до н.э.";
    }
    else if (year_ > 0) {
        return std::to_string(year_) + u8"г. н.э";
    }
    else {
        return u8"0 г.";
    }
}