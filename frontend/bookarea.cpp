#include "bookarea.h"
#include "toQStringList.h"
#include "getCover.h"

BookArea::BookArea(QWidget* parent)
    : QScrollArea(parent)
{
    container = new QWidget(this);
    layout = new FlowLayout(container);

    container->setLayout(layout);

    setWidget(container);
    setWidgetResizable(true);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void BookArea::setBooks(
    const std::vector<Literature>& books)
{
    while (QLayoutItem* item = layout->takeAt(0))
    {
        delete item->widget();
        delete item;
    }

    for (const auto& book : books)
    {
        auto* card = new BookCard(
            QString::fromStdString(book.getTitle()),
            QString::fromStdString(book.getAuthor()),
            getCover(book),
            intoQStringList(book.getTopics()),
            container
            );

        connect(card, &BookCard::clicked,
                this, &BookArea::bookSelected);

        layout->addWidget(card);
    }
}
