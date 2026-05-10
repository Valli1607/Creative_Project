#include"Library.h"
#include<iostream>
#include<algorithm>
#include<fstream>
#include<sstream>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
Library::Library() {}
Library:: ~Library() {}
void Library::remakeInd() {
	indAuthor.clear();
	indTopic.clear();
	indDifficulty.clear();
	indRating.clear();
	for (int i = 0; i < books.size(); i++) {
		Literature& book = books[i];
		indAuthor[book.getAuthor()].push_back(i);
		for (auto topic : book.getTopics()) {
			indTopic[topic].push_back(i);
		}
		indDifficulty[book.getDifficulty()].push_back(i);
		indRating[book.getRating()].push_back(i);
	}
}
void Library::addBook(const Literature& b) {
	books.push_back(b);
	remakeInd();
}
void Library::RemoveBook(int ind) {
	if (ind < 0 || ind >= books.size()) return;
	books.erase(books.begin() + ind);
	remakeInd();
}
int Library::size() {
	return books.size();
}
bool Library::empty() {
	return books.empty();
}
void Library::clear() {
	books.clear();
	remakeInd();
}
Literature& Library::operator[](int ind) {
	if (ind > 0 && ind < books.size()) {
		return books[ind];
	}
	return Literature();
}
void Library::print() {
	for (auto i : books) {
		std::cout << "Title: " << i.getTitle() << ", Author: " << i.getAuthor() << std::endl;
	}
}
std::vector<Literature> Library::findAuthor(std::string& aut) {
	std::vector<Literature> res;
	auto it = indAuthor.find(aut);
	if (it != indAuthor.end()) {
		for (int idx : it->second) {
			res.push_back(books[idx]);
		}
	}
	return res;
}
std::vector<Literature> Library::findTopic(std::string& top) {
	std::vector<Literature> res;
	auto it = indTopic.find(top);
	if (it != indTopic.end()) {
		for (int i : it->second) {
			res.push_back(books[i]);
		}
	}
	return res;
}
std::vector<Literature> Library::findDifficulty(int d) {
	std::vector<Literature> res;
	auto it = indDifficulty.find(d);
	if (it != indDifficulty.end()) {
		for (int i : it->second) {
			res.push_back(books[i]);
		}
	}
	return res;
}
std::vector<Literature> Library::findRating(float r) {
	std::vector<Literature> res;
	auto it = indRating.find(r);
	if (it != indRating.end()) {
		for (int i : it->second) {
			res.push_back(books[i]);
		}
	}
	return res;
}
std::vector<Literature> Library::findTitle(std::string& tit) {
	std::vector<Literature> res;
	for (auto& i : books) {
		if (i.getTitle() == tit) {
			res.push_back(i);
		}
	}
	return res;
}
std::vector<std::string> Library::UnicAuthor() {
	std::vector<std::string> res;
	for (const auto& book : books) {
		if (std::find(res.begin(),res.end(),book.getAuthor())==res.end()) {
			res.push_back(book.getAuthor());
		}
	}
	return res;
}
std::vector<std::string> Library::UnicTopics() {
	std::vector<std::string> res;
	for (const auto& book : books) {
		for (const auto& topic : book.getTopics()) {
			if (std::find(res.begin(), res.end(), topic) == res.end()) {
				res.push_back(topic);
			}
		}
	}
	return res;
}
std::vector<std::string> Library::UnicTags() {
	std::vector<std::string> res;
	for (const auto& book : books) {
		for (const auto& tag : book.getTags()) {
			if (std::find(res.begin(), res.end(), tag) == res.end()) {
				res.push_back(tag);
			}
		}
	}
	return res;
}
void Library::loadFile(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open()) {
		std::cout << "Couldn't open the file: " << filename << std::endl;
		return;
	}

	// Читаем весь файл в строку
	std::stringstream buffer;
	buffer << file.rdbuf();
	std::string content = buffer.str();

	try {
		// Парсим весь файл как один JSON массив
		json data = json::parse(content);

		// Проверяем, что это массив
		if (!data.is_array()) {
			std::cout << "JSON не является массивом" << std::endl;
			return;
		}

		// Проходим по каждому элементу массива
		for (const auto& item : data) {
			std::string title = item.value("title", "Unknown");
			std::string author = item.value("author", "Unknown");
			int difficulty = item.value("difficulty", 0);
			float rating = item.value("rating", 0.0f);
			std::string desc = item.value("description", "");
			int year = item.value("year", 0);

			std::vector<std::string> topics;
			if (item.contains("topics") && item["topics"].is_array()) {
				topics = item["topics"].get<std::vector<std::string>>();
			}

			std::vector<std::string> tags;
			if (item.contains("tags") && item["tags"].is_array()) {
				tags = item["tags"].get<std::vector<std::string>>();
			}

			OriginDate date(year);
			Literature book(title, author, date, difficulty, rating, topics, tags, desc);
			addBook(book);
		}

		std::cout << "Загружено книг: " << books.size() << std::endl;

	}
	catch (const json::parse_error& e) {
		std::cout << "Ошибка парсинга JSON: " << e.what() << std::endl;
		std::cout << "Позиция ошибки: " << e.byte << std::endl;
	}
}
