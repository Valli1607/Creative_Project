#include "searchpage.h"

SearchPage::SearchPage(QWidget* parent, Recommender * recommender)
    : QWidget(parent), backend(recommender)
{
    layout = new QVBoxLayout(this);

    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Search books...");

    titleLabel = new QLabel("Search results", this);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold;");

    resultsArea = new BookArea(this);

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
    titleLabel->setText("Search results for: " + query);

    auto results = backend.search(query); // assumed future API

    resultsArea->setBooks(results);
}
