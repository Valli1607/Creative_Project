//
// Created by ritias on 23.04.2026.
//

#include "../include/OriginDate.h"
#include <string>

OriginDate::OriginDate(int year): year_(year){}
OriginDate::OriginDate() : year_(0){}
OriginDate::~OriginDate() {}
std::ostream& operator<<(std::ostream& out, const OriginDate& date) {
    out << date.getYear();
    return out;
}