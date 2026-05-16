#include"User.h"
#include<iostream>
#include<string>
#include <vector>
#include <algorithm>
std::string UserProfile::getName() {
	return username;
}
std::vector<std::string>& UserProfile::getTags() {
	return preferences_tags;
}
std::vector<std::string>& UserProfile::getTopics() {
	return preferences_topics;
}
std::vector<Literature>& UserProfile::getHistory() {
	return history;
}
std::vector<Literature>& UserProfile::getLiked() {
	return liked;
}
std::vector<Literature>& UserProfile::getDisLiked() {
	return disliked;
}
void UserProfile::addDisLiked(const Literature& book) {
	disliked.insert(disliked.begin(), book);
}
void UserProfile::addLiked(const Literature& book) {
	liked.insert(liked.begin(), book);
}
void UserProfile::addHistory(const Literature& book) {
	history.insert(history.begin(), book);
	if (history.size() > 10) {
		history.pop_back();
	}
}
void UserProfile::addTopic(const Literature& book) {
	for (const auto& it : book.getTopics()) {
        if (std::find(preferences_topics.begin(), preferences_topics.end(), it) == preferences_topics.end()) {
			preferences_topics.insert(preferences_topics.begin(), it);
		}
	}
}
void UserProfile::addTag(const Literature& book) {
	for (const auto& it : book.getTags()) {
		if (std::find(preferences_tags.begin(), preferences_tags.end(), it) == preferences_tags.end()) {
			preferences_tags.insert(preferences_tags.begin(), it);
		}
	}
}
void UserProfile::setName(std::string name) {
	username = name;
}
void UserProfile::delLiked(const Literature& book) {
	auto it = std::find_if(liked.begin(), liked.end(), [&book](const Literature& b) { return b.getAuthor() == book.getAuthor() && b.getTitle() == book.getTitle(); });
	if (it != liked.end()) {
		liked.erase(it);
	}
}
void UserProfile::delDisLiked(const Literature& book) {
	auto it = std::find_if(disliked.begin(), disliked.end(), [&book](const Literature& b) { return b.getAuthor() == book.getAuthor() && b.getTitle() == book.getTitle(); });
	if (it != disliked.end()) {
		disliked.erase(it);
	}
}
void UserProfile::delTopic(const Literature& book) {
	for (const auto& it : book.getTopics()) {
		auto i = std::find(preferences_topics.begin(), preferences_topics.end(), it);
		if (i != preferences_topics.end()) {
			preferences_topics.erase(i);
		}
	}
}
void UserProfile::delTag(const Literature& book) {
	for (const auto& it : book.getTags()) {
		auto i = std::find(preferences_tags.begin(), preferences_tags.end(), it);
		if (i != preferences_tags.end()) {
			preferences_tags.erase(i);
		}
	}
}
void UserProfile::delTopic(const std::string top) {
	auto it = std::find(preferences_topics.begin(), preferences_topics.end(),top);
	if (it != preferences_topics.end()) {
		preferences_topics.erase(it);
	}
}
void UserProfile::delTag(const std::string tag) {
	auto it = std::find(preferences_tags.begin(), preferences_tags.end(),tag);
	if (it != preferences_tags.end()) {
		preferences_tags.erase(it);
	}
}
