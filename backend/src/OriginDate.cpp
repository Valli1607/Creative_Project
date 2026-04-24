//
// Created by ritias on 23.04.2026.
//

#include "../include/OriginDate.h"
#include <string>

OriginDate::OriginDate(int year, std::string desc = ""): year_(year), desc_(desc) {}
OriginDate::OriginDate() : year_(0), desc_("") {}
OriginDate::~OriginDate() {}