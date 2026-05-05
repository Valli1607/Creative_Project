#pragma once
#include <string>
#include <vector>
#include "Literature.h"

class UserProfile {
private:
	std::string					username;
	std::vector<std::string>	preferences_tags;
	std::vector<std::string>	preferences_topics;
	std::vector<Literature>		history;
	std::vector<Literature>		liked;

};