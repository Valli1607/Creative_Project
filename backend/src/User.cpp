#include"User.h"
#include<iostream>
#include<string>
std::string UserProfile::getName() {
	return username;
}
std::vector<std::string> UserProfile::getTags() {
	return preferences_tags;
}
std::vector<std::string> UserProfile::getTopics() {
	return preferences_topics;
}
std::vector<Literature>& UserProfile::getHistory() {
	return history;
}
std::vector<Literature>& UserProfile::getLiked() {
	return liked;
}
void UserProfile::addLiked(const Literature& book) {
	liked.push_back(book);
}
void UserProfile::addHistory(const Literature& book) {
	history.push_back(book);
}
void UserProfile::addTopic(const Literature& book) {
	preferences_topics.push_back(book.getTags());
}
void UserProfile::addTags(const Literature& book) {
	preferences_tags.push_back(book.getTags());
}
