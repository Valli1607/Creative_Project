#include "bookpage.h"
#include <QLayout>
#include <QPushButton>
#include <QScrollArea>
#include "toQStringList.h"
#include "getCover.h"

BookPage::BookPage(QWidget* parent)
    : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);

    // BACK BUTTON
    backBtn = new QPushButton("← Назад");
    connect(backBtn, &QPushButton::clicked,
            this, &BookPage::backRequested);

    // LIKE BUTTON
    likeButton = new QPushButton();
    connect(likeButton, &QPushButton::clicked, this, [this] () {emit like(titleLabel->text()); ;});


    // COVER
    coverLabel = new QLabel;
    coverLabel->setAlignment(Qt::AlignCenter);

    // TITLE
    titleLabel = new QLabel;
    titleLabel->setAlignment(Qt::AlignCenter);

    // AUTHOR
    authorLabel = new QLabel;
    authorLabel->setAlignment(Qt::AlignCenter);

    // DATE
    dateLabel = new QLabel;
    dateLabel->setAlignment(Qt::AlignCenter);

    // Instead of adding descriptionLabel directly to the layout:
    descriptionLabel = new QLabel;
    descriptionLabel->setWordWrap(true);

    QScrollArea* scrollArea = new QScrollArea;
    scrollArea->setWidget(descriptionLabel);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setMinimumHeight(100);


    // TAGS AND TOPICS
    tagsContainer = new QWidget();
    topicsContainer = new QWidget();

    tagsLabel = new QLabel(tagsContainer);
    topicsLabel = new QLabel(topicsContainer);

    tagsLabel->setWordWrap(true);
    topicsLabel->setWordWrap(true);

    auto* tagsLayout = new QVBoxLayout(tagsContainer);
    auto* topicsLayout = new QVBoxLayout(topicsContainer);

    tagsContainer->setLayout(tagsLayout);
    topicsContainer->setLayout(topicsLayout);

    mainLayout->addWidget(backBtn);
    mainLayout->addWidget(coverLabel);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(authorLabel);
    mainLayout->addWidget(dateLabel);
    mainLayout->addWidget(likeButton);
    mainLayout->addWidget(scrollArea);
    tagsLayout->addWidget(tagsLabel);
    topicsLayout->addWidget(topicsLabel);

    mainLayout->addWidget(topicsContainer);
    mainLayout->addWidget(tagsContainer);
    setLayout(mainLayout);
}

void BookPage::setBook(const Literature& book) {
    curBook = book;
    coverLabel->setPixmap(getCover(book));
    titleLabel->setText(QString::fromStdString(book.getTitle()));
    authorLabel->setText(QString::fromStdString(book.getAuthor()));
    dateLabel->setText(QString::fromUtf8(book.getDate().getYear().c_str()));
    descriptionLabel->setText(QString::fromStdString(book.getDesc()));

    tagsLabel->setText("Темы: " +
                       intoQStringList(book.getTags()).join("  • ")
                       );

    topicsLabel->setText("Теги: " +
                         intoQStringList(book.getTopics()).join("  • ")
                         );
    likeButton->setText(isLikedFn(book) ? "♥" : "♡");
}
