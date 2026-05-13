#include "homepage.h"

HomePage::HomePage(QWidget* parent, Recommender * recommender)
    : QWidget(parent), backend(recommender)
{
    layout = new QVBoxLayout(this);

    // -------------------
    // Greeting
    // -------------------
    greetingLabel = new QLabel("Welcome!", this);
    greetingLabel->setStyleSheet("font-size: 20px; font-weight: bold;");


    greetingLabel->setText(
        "Welcome, " +
        QString::fromStdString(backend->getUsername())
        );

    recommendationsArea->setBooks(backend->getRecommendedBooks());

    // -------------------
    // Search bar
    // -------------------
    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Search books...");

    connect(searchBar, &QLineEdit::returnPressed,
            this, [this]()
            {
                emit searchRequested(searchBar->text());
            });

    // -------------------
    // Recommendations
    // -------------------
    recommendationsArea = new BookArea(this);

    layout->addWidget(greetingLabel);
    layout->addWidget(searchBar);
    layout->addWidget(new QLabel("Recommendations"));
    layout->addWidget(recommendationsArea);

    setLayout(layout);
}
