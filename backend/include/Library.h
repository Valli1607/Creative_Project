#pragma once
#include<iostream>
#include<map>
#include<vector>
#include "Literature.h"
#include<algorithm>
#include<string>
class Library
{
	std::vector<Literature> books;
	std::map<std::string, std::vector<int>> indAuthor;
	std::map<std::string, std::vector<int>> indTopic;
	std::map<int, std::vector<int>> indDifficulty;
	void remakeInd();
public:
	Library();
	~Library();
	Library(const std::string filename);
	void addBook(const Literature&);
	void RemoveBook(int);
	int size();
	bool empty();
	void clear();
	Literature& operator[](int);
	void print();
    std::vector<Literature> findAuthor(const std::string& aut);
    std::vector<Literature> findTopic(const std::string& top);
	std::vector<Literature> findDifficulty(int);
    std::vector<Literature> findTitle(const std::string& tit);
	std::vector<std::string> UnicAuthor();
	std::vector<std::string> UnicTopics();
	std::vector<std::string> UnicTags();
	void loadFile(const std::string& filename);
};
