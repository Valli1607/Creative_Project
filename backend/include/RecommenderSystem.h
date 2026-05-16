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
	std::string toLower(const std::string& str);
public:
    Recommender();
    Recommender(Library* lib, UserProfile* us);
	~Recommender();

	void setUserName(const std::string& name);
    void setUserTopics(const std::vector <std::string>& top);
    void setUserTags(const std::vector<std::string>& tag);

	void updatePreference(const Literature& likeBook);
	void addDisLiked(const Literature& book);
	bool isLiked(const Literature& book) const;
	bool isDisliked(const Literature& book) const;
	void addToHistory(const Literature& book) { user->addHistory(book); }
	void saveUserData(const std::string& filename) const;
	void loadUserData(const std::string& filename);
	std::vector<Literature> recommend(int top);
	std::vector<Literature> search(const std :: string query);

	std::string getUserName() const;
	std::vector<Literature> getUserLiked() const;
	std::vector<Literature> getUserDisLiked() const;
	std::vector<Literature> getUserHistory() const;
	std::vector<std::string> getUserTopics() const;
    std::vector <std::string> getUserTags() const;

	std::vector<Literature> searchByTitle(const std::string& title) const;
	std::vector<Literature> searchByAuthor(const std::string& author) const;
	std::vector<Literature> searchByTopic(const std::string& topic) const;
	std::vector<Literature> searchByTag(const std::string& tag) const;

	Literature getBookByIndex(int index) const;
	Literature findBookTitleAuthor(const std::string& title, const std::string& author) const;

    bool hasBook(const std::vector<Literature>& vec, const Literature book) const;
	void removeBook(std::vector<Literature>& vec, const Literature& book);
};
