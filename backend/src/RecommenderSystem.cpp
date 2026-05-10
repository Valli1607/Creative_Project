#include"RecommenderSystem.h"
#include<cmath>
Recommender::Recommender(Library* lib, UserProfile* us) : library(lib), user(us) {}
Recommender::~Recommender() {}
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
float Recommender::Similarity(const std::vector<float> a, const std::vector<float> b) {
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
	int resCount = std::min(top, score.size());
	for (int i = 0; i < resCount; i++) {
		res.push_back((*library)[score[i].second]);
	}
	return res;
}
void Recommender::updatePreference(const Literature& likebook) {
	user->addLiked(book);
	for (const auto& topic : likebook.getTopics()) {
		user->addTopic(topic);
	}
	for (const auto& tag : likebook.getTags()) {
		user->addTag(tag);
	}
}
