#include "searchpage.h"

SearchPage::SearchPage(QWidget* parent, Recommender * recommender)
    : QWidget(parent), backend(recommender)
{
    layout = new QVBoxLayout(this);

    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Поиск...");

    titleLabel = new QLabel("Результаты поиска", this);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold;");

    resultsArea = new BookArea(this);
    connect(resultsArea, &BookArea::bookSelected, this, [this](const QString title) {emit bookSelected(title);});

    connect(searchBar, &QLineEdit::returnPressed,
            this, [this]()
            {
                performSearch(searchBar->text());
                emit searchRequested(searchBar->text());
            });

    layout->addWidget(searchBar);
    layout->addWidget(titleLabel);
    layout->addWidget(resultsArea);

    setLayout(layout);
}

void SearchPage::performSearch(const QString& query)
{
    titleLabel->setText("Результаты поиска по запросу: " + query);

    auto results = backend->search(query.toStdString()); // assumed future API

    resultsArea->setBooks(results);
}
