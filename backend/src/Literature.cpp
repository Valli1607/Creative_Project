//
// Created by ritias on 23.04.2026.
//
#include "../include/Literature.h"
#include<iostream>
#include <utility>

Literature::Literature(std::string  title, std::string author, const OriginDate& date, int difficulty, float rating, std::vector<std::string> topics, std::vector<std::string> tags, std::string desc) : title_(std::move(title)), author_(std::move(author)), date_(date), difficulty_(difficulty), rating_(rating), topics_(std::move(topics)), tags_(std::move(tags)), desc_(std::move(desc)) {}

Literature::~Literature() = default;

Literature::Literature() : difficulty_(0), rating_(0) {}

std::string Literature::getTitle() const {return title_;}
std::string Literature::getAuthor()	const { return author_; }
OriginDate Literature::getDate() const { return date_; }
int Literature::getDifficulty()	const { return difficulty_; }
float Literature::getRating() const { return rating_; }
std::vector<std::string> Literature::getTopics() const { return topics_;}
std::vector<std::string> Literature::getTags() const { return tags_; }
std::string Literature::getDesc() const { return desc_; }

void Literature::setTitle(const std::string& title) { title_ = title; }
void Literature::setAuthor(const std::string& author) { author_ = author; }
void Literature::setDate(const OriginDate& date) { date_ = date; }
void Literature::setDifficulty(int difficulty) { difficulty_ = difficulty; }
void Literature::setRating(float rating) { rating_ = rating; }
void Literature::setTopics(const std::vector<std::string>& topics) { topics_ = topics; }
void Literature::setTags(const std::vector<std::string>& tags) { tags_ = tags; }
void Literature::setDesc(const std::string& desc) { desc_ = desc; }
std::ostream& operator<<(std::ostream& out, const Literature& l) {
	out << "Title: " << l.getTitle()<<std::endl;
	out << "Author: " << l.getAuthor() << std::endl;
	out << "Date: " << l.getDate().getYear()<< std::endl;
	out << "Desc: " << l.getDesc() << std::endl;
	out << "Difficulty: " << l.getDifficulty() << std::endl;
	out << "Raiting: " << l.getRating() << std::endl;
	out << "Topics: ";
	for (const auto& item : l.getTopics()) {
		out << item << ", ";
	}
	out << std::endl;
	out << "Tags: ";
	for (const auto& item : l.getTags()) {
		out << item << ", ";
	}
	out << std::endl;
	return out;
}