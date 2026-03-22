#pragma once
#include <string>
#include <vector>

struct OriginDate {
	int year;
	std::string desc;

	OriginDate(int year_, std::string desc_ = "") : year(year_), desc(desc_) {}
};

class Literature {
private:
	std::string title;
	std::string author; //MAYBE create separate Author class?
	std::OriginDate date;
	int difficulty;
	float rating;
	std::vector<std::string> topics;
	std::vector<std::string> tags;
	std::string desc;
public:
	Literature(std::string title_, std::string author_, OriginDate date_, int difficulty_, float rating_, std::vector<std::string> topics_, std::vector<std::string> tags_, std::string desc_) : title(title_), author(author_), date(date_), difficulty(difficulty_), rating(rating_), topics(topics_), tags(tags_), desc(desc_) {}

	std::string getTitle()					const {return title}
	std::string getAuthor()					const { return author }
	OriginDate getDate()					const { return date }
	int getDifficulty()						const { return difficulty }
	float getRating()						const { return rating }
	std::vector<std::string> getTopics()	const { return topics }
	std::vector<std::string> getTags()		const { return tags }
	std::string getDesc()					const { return desc }

	void setTitle(const std::string& title_) { title = title_ }
	void setAuthor(const std::string& author_) { author = author_ }
	void setDate(const OriginDate& date_) { date = date_ }
	void setDifficulty(int difficulty_) { difficulty = difficulty_ }
	void setRating(float rating_) { rating = rating_ }
	void setTopics(const std::vector<std::string>& topics_) { topics = topics_ }
	void setTags(const std::vector<std::string>& tags_) { tags = tags_ }
	void setDesc(const std::string& desc_) { desc = desc_ }

};