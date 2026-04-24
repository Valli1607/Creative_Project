#pragma once
#include<iostream>
#include<map>
#include<vector>
#include "Literature.h"
#include<string>
class Library
{
	std::vector<Literature> books_;
	std::map<std::string, std::vector<int>> indAuthor;
	std::map<std::string, std::vector<int>> indTopic;
	std::map<int, std::vector<int>> indDifficulty;
	std::map<float, std::vector<int>> indRaiting;
public:
	Library();
	~Library();
	void addBook(const Literature& b);
	void RemoveBook(int ind);
};