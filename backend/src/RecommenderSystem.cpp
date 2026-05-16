#include"RecommenderSystem.h"
#include<cmath>
#include <fstream>
#include<algorithm>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
Recommender::Recommender() {
    library = new Library();
    user = new UserProfile();
    loadUserData("cache.json");
}
Recommender::Recommender(Library* lib, UserProfile* us) : library(lib), user(us) {
    loadUserData("cache.json");
}
Recommender::~Recommender() {
    saveUserData("cache.json");
    delete library;
    delete user;
}
void Recommender::setUserName(const std::string& name) {
	user->setName(name);
}
void Recommender::setUserTopics(const std::vector<std::string>& topics) {
	user->getTopics() = topics;
}
void Recommender::setUserTags(const std::vector<std::string>& tags) {
	user->getTags() = tags;
}
std::string Recommender::toLower(const std::string& str){
	std::string result = str;
	for (char& c : result) {
		c = std::tolower(static_cast<unsigned char>(c));
	}
	return result;
}
bool Recommender::hasBook(const std::vector<Literature>& vec, const Literature book) const{
    return std::find(vec.begin(), vec.end(),
        book) != vec.end();
}
void Recommender::removeBook(std::vector<Literature>& vec, const Literature& book){
	auto it = std::find_if(vec.begin(), vec.end(),
		[&book](const Literature& b) {
			return b.getTitle() == book.getTitle() &&
				b.getAuthor() == book.getAuthor();
		});
	if (it != vec.end()) {
		vec.erase(it);
	}
}
std::vector<float> Recommender::GetBook(const Literature& book, std::vector<std::string> unicA, std::vector<std::string> unicTop, std::vector<std::string> unicTags) {
	std::vector<float> res;
	res.push_back(book.getDifficulty() / 10.0f);
	for (const auto& author : unicA) {
		if (book.getAuthor() == author) {
			res.push_back(1.0f);
		}
		else {
			res.push_back(0.0f);
		}
	}
	for (const auto& topic : unicTop) {
		bool hasTop = false;
		for (const auto& booktop : book.getTopics()) {
			if (booktop == topic) {
				hasTop = true;
				break;
			}
		}
		res.push_back(hasTop ? 1.0f : 0.0f);
	}
	for (const auto& tag : unicTags) {
		bool hasTag = false;
		for (const auto& bookTag : book.getTags()) {
			if (bookTag == tag) {
				hasTag = true;
				break;
			}
		}
		res.push_back(hasTag ? 1.0f : 0.0f);
	}
	return res;
}
std::vector<float> Recommender::getUserProfile() {
	std::vector<float> profile;
	if (user->getLiked().empty() && user->getHistory().empty()) {
		return profile;
	}
	std::vector<std::string> unicA = library->UnicAuthor();
	std::vector<std::string> unicTags = library->UnicTags();
	std::vector<std::string> unicTop = library->UnicTopics();
	int countB = 0;
	for (int i = 0; i < user->getLiked().size(); i++) {
		std::vector<float> vecBook = GetBook(user->getLiked()[i], unicA, unicTop, unicTags);
		for (auto& val : vecBook) {
			val *= 2.0f;
		}
		if (countB == 0) {
			profile = vecBook;
		}
		else {
			for (int j = 0; j < profile.size(); j++) {
				profile[j] += vecBook[j];
			}
		}
		countB += 2;
	}
	for (int i = 0; i < user->getDisLiked().size(); i++) {
		std::vector<float> vecBook = GetBook(user->getDisLiked()[i], unicA, unicTop, unicTags);
		for (auto& val : vecBook) {
			val *= -0.5f;
		}
		if (countB == 0) {
			profile = vecBook;
		}
		else {
			for (int j = 0; j < profile.size(); j++) {
				profile[j] += vecBook[j];
			}
		}
		countB += 1;
	}
	for (int i = 0; i < user->getHistory().size(); i++) {
		std::vector<float> vecBook = GetBook(user->getHistory()[i], unicA, unicTop, unicTags);
		for (auto& val : vecBook) {
			val *= 0.5f;
		}
		if (countB == 0) {
			profile = vecBook;
		}
		else {
			for (int j = 0; j < profile.size(); j++) {
				profile[j] += vecBook[j];
			}
		}
		countB += 1;
	}
	for (int i = 0; i < profile.size(); i++) {
		profile[i] /= countB;
	}
	return profile;
}
float Recommender::Similarity(const std::vector<float>& a, const std::vector<float>& b) {
	if (a.size() != b.size() || a.empty()) return 0.0f;
	float d=0.0f, A=0.0f, B=0.0f;
	for (int i = 0; i < a.size(); i++) {
		d += a[i] * b[i];
		A += a[i] * a[i];
		B += b[i] * b[i];
	}
	if (A == 0.0f || B == 0.0f) return 0.0f;
	return d / (std::sqrt(A) * std::sqrt(B));
}
std::vector<Literature> Recommender::recommend(int top) {
	std::vector<Literature> res;
	std::vector<float> usProf = getUserProfile();
	if (usProf.empty()) {
		for (int i = 0; i < top; i++) {
			res.push_back((*library)[i]);
		}
		return res;
	}
	std::vector<std::string> unicA = library->UnicAuthor();
	std::vector<std::string> unicTop = library->UnicTopics();
	std::vector<std::string> unicTags = library->UnicTags();
	std::vector<std::pair<float, int>> score;
	for (int i = 0; i <library->size(); i++) {
		const Literature& book = (*library)[i];
		bool read=false;
		for (const auto& like : user->getLiked()) {
			if (book.getTitle() == like.getTitle()) {
				read = true;
				break;
			}
		}
		for (const auto& hist : user->getHistory()) {
			if (hist.getTitle() == book.getTitle()) {
				read = true;
				break;
			}
		}
		if (!read) {
			std::vector<float> vecBook = GetBook(book, unicA, unicTop, unicTags);
			float sim = Similarity(vecBook, usProf);
			score.push_back({ sim, i });
		}
	}
	std::sort(score.begin(), score.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    int resCount = std::min(top, static_cast<int>(score.size()));
	for (int i = 0; i < resCount; i++) {
		res.push_back((*library)[score[i].second]);
	}
	return res;
}
void Recommender::updatePreference(const Literature& likebook) {
	auto& liked = user->getLiked();
	auto& disliked = user->getDisLiked();
	if (hasBook(liked, likebook)) {
		removeBook(liked, likebook);
	}
	else {
		liked.push_back(likebook);
		if (hasBook(disliked, likebook)) {
			removeBook(disliked, likebook);
		}
	}
}
std::vector<Literature> Recommender::search(const std::string query) {
	if (query.empty()) return std::vector<Literature>();
	std::vector<Literature> res;
	std::string lowQuery = toLower(query);
	for (int i = 0; i < library->size(); i++) {
		const Literature& book = (*library)[i];
		std::string title = book.getTitle();
		std::string author = book.getAuthor();
		if (toLower(title).find(lowQuery) != std::string::npos || toLower(author).find(lowQuery) != std::string::npos) {
			res.push_back(book);
			continue;
		}
		bool topfound = false;
		for (const auto& top : book.getTopics()) {
			if (toLower(top).find(lowQuery) != std::string::npos) {
				res.push_back(book);
				topfound = true;
				break;
			}
		}
		if (topfound) continue;
		for (const auto& tag : book.getTags()) {
			if (toLower(tag).find(lowQuery) != std::string::npos) {
				res.push_back(book);
				break;
			}
		}
	}
	return res;
}
void Recommender::saveUserData(const std::string& filename) const {
	json data;
    data["username"] = user->getName();
	data["preferences_tags"] = user->getTags();
	data["preferences_topics"] = user->getTopics();
	json likedArray = json::array();
	for (const auto& book : user->getLiked()) {
		likedArray.push_back({
			{"title", book.getTitle()},
			{"author", book.getAuthor()}
			});
	}
	data["liked"] = likedArray;
	json dislikedArray = json::array();
	for (const auto& book : user->getDisLiked()) {
		dislikedArray.push_back({
			{"title", book.getTitle()},
			{"author", book.getAuthor()}
			});
	}
	data["disliked"] = dislikedArray;
	json historyArray = json::array();
	for (const auto& book : user->getHistory()) {
		historyArray.push_back({
			{"title", book.getTitle()},
			{"author", book.getAuthor()}
			});
	}
	data["history"] = historyArray;
	std::ofstream file(filename);
	file << data.dump(4);
}
void Recommender::loadUserData(const std::string& filename) {
	std::ifstream file(filename);
    if (!file.is_open() || file.eof()) return;
	json data;
    try {
        file >> data;
    }
    catch (...) {
        data = json::object();
    }

    user->setName(data.value("username", "User"));
	user->getTags() = data.value("preferences_tags", std::vector<std::string>());
	user->getTopics() = data.value("preferences_topics", std::vector<std::string>());
	if (data.contains("liked") && data["liked"].is_array()) {
		for (const auto& item : data["liked"]) {
			std::string title = item.value("title", "");
			std::string author = item.value("author", "");
            Literature book = findBookTitleAuthor(title, author);
			if (book.getTitle() != "Unknown") {
				user->addLiked(book);
			}
		}
	}
	if (data.contains("disliked") && data["disliked"].is_array()) {
		for (const auto& item : data["disliked"]) {
			std::string title = item.value("title", "");
			std::string author = item.value("author", "");
            Literature book = findBookTitleAuthor(title, author);
			if (book.getTitle() != "Unknown") {
				user->addDisLiked(book);
			}
		}
	}
	if (data.contains("history") && data["history"].is_array()) {
		for (const auto& item : data["history"]) {
			std::string title = item.value("title", "");
			std::string author = item.value("author", "");
            Literature book = findBookTitleAuthor(title, author);
			if (book.getTitle() != "Unknown") {
				user->addHistory(book);
			}
		}
    }
}
std::string Recommender::getUserName() const {
	return user->getName();
}
std::vector<Literature> Recommender::getUserLiked() const {
	return user->getLiked();
}
std::vector<Literature> Recommender::getUserHistory() const {
	return user->getHistory();
}
std::vector < std::string > Recommender::getUserTopics() const {
	return user->getTopics();
}
std::vector<std::string> Recommender::getUserTags() const {
	return user->getTags();
}
std::vector<Literature> Recommender::searchByTitle(const std::string& title) const {
	std::string tit = title;
	return library->findTitle(tit);
}
std::vector<Literature> Recommender::searchByAuthor(const std::string& author) const {
	std::string auth = author;
	return library->findAuthor(auth);
}
std::vector<Literature> Recommender::searchByTopic(const std::string& topic) const {
	std::string top = topic;
	return library->findTopic(top);
}
std::vector<Literature> Recommender::searchByTag(const std::string& tag) const {
	std::vector<Literature> result;
	for (int i = 0; i < library->size(); ++i) {
		const Literature& book = (*library)[i];
		const auto& tags = book.getTags();
		if (std::find(tags.begin(), tags.end(), tag) != tags.end()) {
			result.push_back(book);
		}
	}
	return result;
}
Literature Recommender::getBookByIndex(int index) const {
	if (index >= 0 && index < library->size()) {
		return (*library)[index];
	}
	return Literature();
}
std::vector<Literature> Recommender::getUserDisLiked() const {
	return user->getDisLiked();
}
Literature Recommender::findBookTitleAuthor(const std::string& title, const std::string& author) const {
	for (int i = 0; i < library->size(); ++i) {
		const Literature& book = (*library)[i];
		if (book.getTitle() == title && book.getAuthor() == author) {
			return book;
		}
	}
	return Literature();
}
void Recommender::addDisLiked(const Literature& book) {
	auto& liked = user->getLiked();
	auto& disliked = user->getDisLiked();

	if (hasBook(disliked, book)) {
		removeBook(disliked, book);
	}
	else {
		disliked.push_back(book);
		if (hasBook(liked, book)) {
			removeBook(liked, book);
		}
	}
}
bool Recommender::isLiked(const Literature& book) const {
	return hasBook(user->getLiked(), book);
}
bool Recommender::isDisliked(const Literature& book) const {
	return hasBook(user->getDisLiked(), book);
}
