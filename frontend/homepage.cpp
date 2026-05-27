#include "homepage.h"

HomePage::HomePage(QWidget* parent, Recommender * recommender)
    : QWidget(parent), backend(recommender)
{
    layout = new QVBoxLayout(this);

    // -------------------
    // Greeting
    // -------------------
    greetingLabel = new QLabel(this);
    greetingLabel->setStyleSheet("font-size: 20px; font-weight: bold;");


    greetingLabel->setText(
        "Добро пожаловать, " +
        QString::fromStdString(backend->getUserName())
        + "!");

    recommendationsArea = new BookArea(this);

    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Поиск...");

    connect(searchBar, &QLineEdit::returnPressed,
            this, [this]()
            {
                emit searchRequested(searchBar->text());
            });

    connect(recommendationsArea, &BookArea::bookSelected, this, [this](const QString title) {emit bookSelected(title);});



    layout->addWidget(greetingLabel);
    layout->addWidget(searchBar);
    layout->addWidget(new QLabel("Рекомендации"));
    layout->addWidget(recommendationsArea);

    setLayout(layout);

    recommendationsArea->setBooks(backend->recommend(20));
}
void HomePage::recommend(int n) { //RUNTIME UPDATE
    recommendationsArea->setBooks(backend->recommend(n));
}
