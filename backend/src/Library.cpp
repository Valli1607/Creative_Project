#include"Library.h"
#include<iostream>
Library::Library() {}
Library:: ~Library() {}
void Library::remakeInd() {
	indAuthor.clear();
	indTopic.clear();
	indDifficulty.clear();
	indRating.clear();
	for (int i = 0; i < books_.size(); i++) {
		Literature& book = books_[i];
		indAuthor[book.getAuthor()].push_back(i);
		for (auto topic : book.getTopics()) {
			indTopic[topic].push_back(i);
		}
		indDifficulty[book.getDifficulty()].push_back(i);
		indRating[book.getRating()].push_back(i);
	}
}
void Library::addBook(const Literature& b) {
	books_.push_back(b);
	remakeInd();
}
void Library::RemoveBook(int ind) {
	if (ind < 0 || ind >= books_.size()) return;
	books_.erase(books_.begin() + ind);
	remakeInd();
}
int Library::size() {
	return books_.size();
}
bool Library::empty() {
	return books_.empty();
}
void Library::clear() {
	books_.clear();
	remakeInd();
}
Literature& Library::operator[](int ind){
	if (ind > 0 && ind < books_.size()) {
		return books_[ind];
	}
	return Literature();
}
void Library::print(){
	for (auto i : books_) {
		std::cout << "Title: " << i.getTitle() << ", Author: " << i.getAuthor() << std::endl;
	}
}
std::vector<Literature> Library::findAuthor(std::string aut) {
	std::vector<Literature> res;
	auto it = indAuthor.find(aut);
	if (it != indAuthor.end()) {
		for (int idx : it->second) {
			res.push_back(books_[idx]);
		}
	}
	return res;
}
std::vector<Literature> Library::findTopic(std::string& top) {
	std::vector<Literature> res;
	auto it = indTopic.find(top);
	if (it != indTopic.end()) {
		for (int i : it->second) {
			res.push_back(books_[i]);
		}
	}
	return res;
}
std::vector<Literature> Library::findDifficulty(int d) {
	std::vector<Literature> res;
	auto it = indDifficulty.find(d);
	if (it != indDifficulty.end()) {
		for (int i : it->second) {
			res.push_back(books_[i]);
		}
	}
	return res
}
std::vector<Literature> Library::findRating(float r) {
	std::vector<Literature> res;
	auto it = indRating.find(r);
	if (it != indRating.end()) {
		for (int i : it->second) {
			res.push_back(books_[i]);
		}
	}
	return res;
}
std::vector<Literature> Library::findTitle(std::string& tit) {
	std::vector<Literature> res;
	for (auto& i : books_) {
		if (i.getTitle() == tit) {
			res.push_back(i);
		}
	}
	return res;
}
