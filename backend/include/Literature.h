#pragma once
#include <string>
#include <vector>
#include "OriginDate.h"

class Literature {
private:
	std::string title_;
	std::string author_; //MAYBE create separate Author class?
	OriginDate date_;
	int difficulty_;
	float rating_;
	std::vector<std::string> topics_;
	std::vector<std::string> tags_;
	std::string desc_;
public:
	Literature(std::string title_, std::string author_, const OriginDate& date_, int difficulty_, float rating_, std::vector<std::string> topics_, std::vector<std::string> tags_, std::string desc_);
	Literature();
	~Literature();

	std::string getTitle() const;
	std::string getAuthor() const;
	OriginDate getDate() const;
	int getDifficulty() const;
	float getRating() const;
	std::vector<std::string> getTopics() const;
	std::vector<std::string> getTags() const;
	std::string getDesc() const;

	void setTitle(const std::string& title_);
	void setAuthor(const std::string& author_);
	void setDate(const OriginDate& date_);
	void setDifficulty(int difficulty_);
	void setRating(float rating_);
	void setTopics(const std::vector<std::string>& topics_);
	void setTags(const std::vector<std::string>& tags_);
	void setDesc(const std::string& desc_);
	friend std::ostream& operator<<(std::ostream& out, const Literature& l);
};
