#include "../include/OriginDate.h"
#include <string>

OriginDate::OriginDate(int year): year_(year){}
OriginDate::OriginDate() : year_(0){}
std::string OriginDate::getYear() const {
    if (year_ < 0) {
        return std::to_string(-year_) + u8" г. до н.э.";  // "BC" in Russian
    } else if (year_ > 0) {
        return std::to_string(year_) + u8" г. н.э.";      // "AD" in Russian
    } else {
        return u8"0 г.";
    }
}
