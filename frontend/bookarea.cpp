#include "bookarea.h"

BookArea::BookArea(QWidget* parent)
    : QScrollArea(parent)
{
    container = new QWidget(this);
    layout = new QGridLayout(container);

    container->setLayout(layout);

    setWidget(container);
    setWidgetResizable(true);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

QStringList toQStringList(const std::vector<std::string>& vec)
{
    QStringList list;

    for (const auto& s : vec)
    {
        list << QString::fromStdString(s);
    }

    return list;
}

void BookArea::setBooks(const QVector<Literature>& books)
{
    // clear old widgets
    while (QLayoutItem* item = layout->takeAt(0))
    {
        delete item->widget();
        delete item;
    }

    int row = 0;
    int col = 0;

    for (const auto& book : books)
    {
        BookCard* card = new BookCard(
            QString::fromStdString(book.getTitle()),
            QString::fromStdString(book.getAuthor()),
            QPixmap(), // cover stub
            toQStringList(book.getTopics()),
            container
            );

        connect(card, &BookCard::clicked,
                this, &BookArea::bookSelected);

        layout->addWidget(card, row, col);

        col++;
        if (col >= columns)
        {
            col = 0;
            row++;
        }
    }

    layout->setAlignment(Qt::AlignTop);
}
