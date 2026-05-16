#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Literature.h"

class UserProfile {
private:
	std::string	username;
	std::vector<std::string> preferences_tags;
	std::vector<std::string> preferences_topics;
	std::vector<Literature>	history;
	std::vector<Literature>	liked;
	std::vector<Literature> disliked;
public:
    UserProfile() : username("User") {}
	~UserProfile() {}
	std::string getName();
	std::vector<std::string>& getTags();
	std::vector<std::string>& getTopics();
	std::vector<Literature>& getHistory();
	std::vector<Literature>& getLiked();
	std::vector<Literature>& getDisLiked();
	void addDisLiked(const Literature& book);
	void addLiked(const Literature& book);
	void addHistory(const Literature& book);
	void addTopic(const Literature& book);
	void addTag(const Literature& book);
	void setName(std::string name);
	void delDisLiked(const Literature& book);
	void delLiked(const Literature& book);
	void delTopic(const Literature& book);
	void delTag(const Literature& book);
	void delTopic(const std::string top);
	void delTag(const std::string tag);
};
