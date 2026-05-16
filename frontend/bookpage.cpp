#include "bookpage.h"
#include <QLayout>
#include <QPushButton>

BookPage::BookPage(QWidget* parent)
    : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);

    // BACK BUTTON
    auto* backBtn = new QPushButton("← Back");
    connect(backBtn, &QPushButton::clicked,
            this, &BookPage::backRequested);

    // LIKE BUTTON
    auto* likeButton = new QPushButton();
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

    // DESCRIPTION
    descriptionLabel = new QLabel;
    descriptionLabel->setWordWrap(true);

    // TAGS AND TOPICS
    tagsContainer = new QWidget();
    topicsContainer = new QWidget();

    mainLayout->addWidget(backBtn);
    mainLayout->addWidget(coverLabel);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(authorLabel);
    mainLayout->addWidget(dateLabel);
    mainLayout->addWidget(likeButton);
    mainLayout->addWidget(descriptionLabel);
    mainLayout->addWidget(topicsContainer);
    mainLayout->addWidget(tagsContainer);

    setLayout(mainLayout);
}

QPixmap getCover(const Literature& book) {} //STUB

QStringList toQStringList(const std::vector<std::string>& vec)
{
    QStringList list;

    for (const auto& s : vec)
    {
        list << QString::fromStdString(s);
    }

    return list;
}

void BookPage::setBook(const Literature& book) {
    curBook = book;
    coverLabel->setPixmap(getCover(book)); // STUB
    titleLabel->setText(QString::fromStdString(book.getTitle()));
    authorLabel->setText(QString::fromStdString(book.getAuthor()));
    dateLabel->setText(QString::fromStdString("abba" /* NEED DATE GETTER*/));
    descriptionLabel->setText(QString::fromStdString(book.getDesc()));

    QString tagsText = toQStringList(book.getTags()).join("  •  ");
    QString topicsText = toQStringList(book.getTopics()).join("  •  ");

    likeButton->setText(isLikedFn(book.getTitle()) ? "♥" : "♡");
}
