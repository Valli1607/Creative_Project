#pragma once
#include<iostream>
#include"User.h"
#include"Library.h"
class Recommender {
	Library* library;
	UserProfile* user;
	std::vector<float> GetBook(const Literature& book,std::vector<std::string> unicA,std::vector<std::string> unicTop,std::vector<std::string> unicTags);
	std::vector<float> getUserProfile();
	float Similarity(const std::vector<float>& a, const std::vector<float>& b);
	void updatePreference(Literature& likeBook);
	void addToHistory(const Literature& book) { user->addHistory(book); }
public:
	Recommender(Library* lib,UserProfile* us);
	~Recommender();
	std::vector<Literature> recommend(int top);
};