#include "homepage.h"

HomePage::HomePage(QWidget* parent)
    : QWidget(parent)
{
    layout = new QVBoxLayout(this);

    // -------------------
    // Greeting
    // -------------------
    greetingLabel = new QLabel("Welcome!", this);
    greetingLabel->setStyleSheet("font-size: 20px; font-weight: bold;");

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

void HomePage::setUser(const User& user)
{
    currentUser = user;

    greetingLabel->setText(
        "Welcome, " +
        QString::fromStdString(user.getUsername())
        );

    // ONLY thing we assume exists
    recommendationsArea->setBooks(user.getRecommendedBooks());
}
