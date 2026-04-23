//
// Created by ritias on 23.04.2026.
//

#ifndef _ORIGINDATE_H
#define _ORIGINDATE_H
#include <string>


class OriginDate {
private:
    int year_;
    std::string desc_;
public:
    OriginDate(int year, std::string desc);
    OriginDate();
    ~OriginDate();
};



#endif //_ORIGINDATE_H
