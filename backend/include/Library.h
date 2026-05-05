#pragma once
#include<iostream>
#include<map>
#include<vector>
#include "Literature.h"
#include<string>
class Library
{
	std::vector<Literature> books_;
	std::map<std::string, std::vector<int>> indAuthor_;
	std::map<std::string, std::vector<int>> indTopic_;
	std::map<int, std::vector<int>> indDifficulty_;
	std::map<float, std::vector<int>> indRating_;
	void remakeInd();
public:
	Library();
	~Library();
	void addBook(const Literature&);
	void RemoveBook(int);
	int size();
	bool empty();
	void clear();
	Literature& operator[](int);
	void print();
	std::vector<Literature> findAuthor(std::string& aut);
	std::vector<Literature> findTopic(std::string& top);
	std::vector<Literature> findDifficulty(int);
	std::vector<Literature> findRating(float);
	std::vector<Literature> findTitle(std::string& tit);

};