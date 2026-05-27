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
    return std::find(vec.begin(), vec.end(), book) != vec.end();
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
std::vector<float> Recommender::GetBook(const Literature& book, std::vector<std::string> unicA, std::vector<std::string> unicTop, std::vector<std::string> unicTags) { // функция преобразования книги в числовой вектор
	std::vector<float> res;//результат
	res.push_back(book.getDifficulty() / 10.0f);//нормализуем сложность
	for (const auto& author : unicA) { //проходим по всем возможным авторам
		if (book.getAuthor() == author) {//если автор книги совпадает с текущим автором из списка
			res.push_back(1.0f);//ставим 1
		}
		else {
			res.push_back(0.0f); //иначе ставим 0
		}
	}
	for (const auto& topic : unicTop) {//проходим по всем возможным темам в библиотеке
		bool hasTop = false; //есть ли у книги эта тема
		for (const auto& booktop : book.getTopics()) { //проверяем каждую тему книги
			if (booktop == topic) {//если тема совпадает 
				hasTop = true;//отмечаем, что тема есть
				break;//выходим из цикла
			}
		}
		res.push_back(hasTop ? 1.0f : 0.0f);//добавляем 1, если тема есть, и 0,если нет
	}
	for (const auto& tag : unicTags) {//проходим по всем возможным тегам в библиотеке
		bool hasTag = false;//есть ли у книги этот тег
		for (const auto& bookTag : book.getTags()) { ///проверяем каждый тег книги
			if (bookTag == tag) {//если тег совпадает
				hasTag = true;//отмечаем, что тег есть
				break;//выходим из цикла
			}
		}
		res.push_back(hasTag ? 1.0f : 0.0f); //добавляем 1, если тег есть, и 0, если нет
	}
	return res;//возвращаем готовый вектор
}
std::vector<float> Recommender::getUserProfile() {//функция построения профиля пользователя
	std::vector<float> profile;//вектор профиля
	if (user->getLiked().empty() && user->getHistory().empty()) {//если не ни лайков, ни истории
		return profile;// пустой вектор
	}
	std::vector<std::string> unicA = library->UnicAuthor();//все авторы
	std::vector<std::string> unicTags = library->UnicTags();//все теги
	std::vector<std::string> unicTop = library->UnicTopics();//все темы
	int countB = 0;//счетчик веса
	for (int i = 0; i < user->getLiked().size(); i++) {//обработка лайкнутых книг
		std::vector<float> vecBook = GetBook(user->getLiked()[i], unicA, unicTop, unicTags);//получаем вектор текущей книги
		for (auto& val : vecBook) {//увеличиваем все значения вектора в 2 раза
			val *= 2.0f;
		}
		if (countB == 0) {
			profile = vecBook;//добавляем вектор в профиль
		}
		else {
			for (int j = 0; j < profile.size(); j++) {//последующие книги складываем покомпонентно
				profile[j] += vecBook[j]; 
			}
		}
		countB += 2;//увеличиваем суммарный вес на 2
	}
	for (int i = 0; i < user->getDisLiked().size(); i++) {//дизлайки имеют отрицательный вес - они понижают важность признаков
		std::vector<float> vecBook = GetBook(user->getDisLiked()[i], unicA, unicTop, unicTags); //получаем вектор текущей книги
		for (auto& val : vecBook) {//умножаем на отрицательный вес
			val *= -0.5f;
		}
		if (countB == 0) {//добавляем первый вектор в профиль
			profile = vecBook;
		}
		else {
			for (int j = 0; j < profile.size(); j++) {//последующие вектора складываем покомпонентно
				profile[j] += vecBook[j];
			}
		}
		countB += 1;//увеличиваем суммарный вес на 1
	}
	for (int i = 0; i < user->getHistory().size(); i++) {//история имеет меньший вес, чем лайки
		std::vector<float> vecBook = GetBook(user->getHistory()[i], unicA, unicTop, unicTags);//получаем вектор текущей книги
		for (auto& val : vecBook) {//умножаем на вес
			val *= 0.5f;
		}
		if (countB == 0) { //добавляем вектор в профиль
			profile = vecBook;
		}
		else {
			for (int j = 0; j < profile.size(); j++) {
				profile[j] += vecBook[j];
			}
		}
		countB += 1; //увеличиваем суммарный вес
	}
	for (int i = 0; i < profile.size(); i++) {///делим каждый компонент профиля на сумму весов
		profile[i] /= countB; 
	}
	return profile;//возвращаем готовый профиль
}
float Recommender::Similarity(const std::vector<float>& a, const std::vector<float>& b) { //функция вычисления косинусного сходства между двумя векторами
	if (a.size() != b.size() || a.empty()) return 0.0f; //проверяем, что векторы имеют одинаковую длину
	float d=0.0f, A=0.0f, B=0.0f; //d - скалярное произведение, A - сумма квадратов элементов вектора а, B - сумма квадратов элементов вектора b
	for (int i = 0; i < a.size(); i++) { //проходим по всем элементам векторов
		d += a[i] * b[i]; //накапливаем скалярное произвдение
		A += a[i] * a[i];//накапливаем суммы квадратов для вектора а
		B += b[i] * b[i];//накапливаем суммы квадратов для вектора b
	}
	if (A == 0.0f || B == 0.0f) return 0.0f;//если длина хотя бы одного вектора равна 0 
	return d / (std::sqrt(A) * std::sqrt(B));//формула косинусного сходства 
}
std::vector<Literature> Recommender::recommend(int top) {//функция генерации рекомендаций
	std::vector<Literature> res;//результат
	std::vector<float> usProf = getUserProfile();//профиль пользователя
	if (usProf.empty()) {//если профиль пустой 
		for (int i = 0; i < top; i++) {//просто возвращаем первые top книг из библиотеки
			res.push_back((*library)[i]);
		}
		return res;
	}
	std::vector<std::string> unicA = library->UnicAuthor();//получаем всех авторов 
	std::vector<std::string> unicTop = library->UnicTopics();//получаем все темы
	std::vector<std::string> unicTags = library->UnicTags();//получаем все теги
	std::vector<std::pair<float, int>> score;//вектор для хранеия пар(сходство, индекс)
	for (int i = 0; i <library->size(); i++) {//оцениваем каждую книгу
		const Literature& book = (*library)[i];//текущая книга
		bool read=false;//проверяем, читал ли пользователь книгу
		for (const auto& like : user->getLiked()) {//проверка в списке лайков
			if (book.getTitle() == like.getTitle()) {
				read = true;//книга уже лайкнута
				break;
			}
		}
		for (const auto& hist : user->getHistory()) {//проверка в истории просмотров
			if (hist.getTitle() == book.getTitle()) {
				read = true;//книга уже просмотрена 
				break;
			}
		}
		if (!read) {//если книга новая
			std::vector<float> vecBook = GetBook(book, unicA, unicTop, unicTags);//получаем вектор текущей книги
			float sim = Similarity(vecBook, usProf);//вычисляем сходство
			score.push_back({ sim, i });//сохраняем пару
		}
	}
	std::sort(score.begin(), score.end(), [](const auto& a, const auto& b) { return a.first > b.first; });//сортируем книги по убыванию сходства(самые похожие в начало)
    int resCount = std::min(top, static_cast<int>(score.size()));//берем первые top книг
	for (int i = 0; i < resCount; i++) {//формируем результат
		res.push_back((*library)[score[i].second]);//берем книгу по сохраненному индексу
	}
	return res;//возвращаем рекомендации
}
void Recommender::updatePreference(const Literature& likebook) {
	auto& liked = user->getLiked();
	auto& disliked = user->getDisLiked();
	if (hasBook(liked, likebook)) {
		removeBook(liked, likebook);
	}
	else {
		liked.insert(liked.begin(),likebook);
		if (hasBook(disliked, likebook)) {
			removeBook(disliked, likebook);
		}
	}
}
std::vector<Literature> Recommender::search(const std::string query) {//функция универсального поиска книг
	if (query.empty()) return std::vector<Literature>();//если запрос пустой возвращаем пустой результат
	std::vector<Literature> res;//результат поиска
	std::string lowQuery = toLower(query);////приводим запрос к нижнему регистру
	for (int i = 0; i < library->size(); i++) {//перебираем все книги в библиотеке
		const Literature& book = (*library)[i];//текущая книга
		std::string title = book.getTitle();//получаем название книги
		std::string author = book.getAuthor();//получаем автора книги
		if (toLower(title).find(lowQuery) != std::string::npos || toLower(author).find(lowQuery) != std::string::npos) {//проверяем содержится ли запрос в названии или авторе
			res.push_back(book);//книга подходит 
			continue;//переходим к следующей книге
		}
		bool topfound = false; //нашли ли совпадение в темах
		for (const auto& top : book.getTopics()) {//перебираем все темы книги
			if (toLower(top).find(lowQuery) != std::string::npos) {//проверяем, содержится ли запрос в теме
				res.push_back(book);//добавляем книгу
				topfound = true;//отмечаем, что нашли
				break;//выходим из цикла
			}
		}
		if (topfound) continue; //если уже нашли книгу по теме - переходим к следующей книге
		for (const auto& tag : book.getTags()) {//перебираем все теги книги
			if (toLower(tag).find(lowQuery) != std::string::npos) {//проверяем, содержится ли запрос в теге
				res.push_back(book);//добавляем книгу
				break;//выходим из цикла
			}
		}
	}
	return res;//возвращаем результат поиска
}
void Recommender::saveUserData(const std::string& filename) const {//функция созранения пользовательских данных
	json data;//создаем JSON-объект
    data["username"] = user->getName();//сохраняем имя пользователя
	data["preferences_tags"] = user->getTags(); //сохраняем теги
	data["preferences_topics"] = user->getTopics();//сохраняем темы
	json likedArray = json::array();//создаем JSON-массив
	for (const auto& book : user->getLiked()) { //для каждой книги сохраняем только название и автора
		likedArray.push_back({
			{"title", book.getTitle()},
			{"author", book.getAuthor()}
			});
	}
	data["liked"] = likedArray;//добавляем массив в JSON-объект
	json dislikedArray = json::array();//сохраняем список дизлайкнутых 
	for (const auto& book : user->getDisLiked()) {
		dislikedArray.push_back({
			{"title", book.getTitle()},
			{"author", book.getAuthor()}
			});
	}
	data["disliked"] = dislikedArray;
	json historyArray = json::array();//сохраняем историю просмотра
	for (const auto& book : user->getHistory()) {
		historyArray.push_back({
			{"title", book.getTitle()},
			{"author", book.getAuthor()}
			});
	}
	data["history"] = historyArray;
	std::ofstream file(filename);///открываем файл для записи
	file << data.dump(4);//записываем в файл с отступом 4 пробела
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
