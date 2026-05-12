//
// Created by ritias on 23.04.2026.
//

#ifndef _ORIGINDATE_H
#define _ORIGINDATE_H
#include <string>
#include<iostream>

class OriginDate {
private:
    int year_;
public:
    OriginDate(int year);
    OriginDate();
    ~OriginDate();
    std::string getYear() const;
    //friend std::ostream& operator<<(std::ostream& out, const OriginDate& date);
};



#endif //_ORIGINDATE_H
