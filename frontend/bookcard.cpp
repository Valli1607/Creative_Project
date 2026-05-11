#include "bookcard.h"

BookCard::BookCard(const QString& title,
                   const QString& author,
                   const QPixmap& cover,
                   const QStringList& topics,
                   QWidget* parent)
    : QWidget(parent)
{
    setCursor(Qt::PointingHandCursor);
    setObjectName("BookCard");

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(6);
    layout->setContentsMargins(8, 8, 8, 8);

    // COVER
    coverLabel = new QLabel(this);
    coverLabel->setPixmap(cover.scaled(120, 180,
                                       Qt::KeepAspectRatio,
                                       Qt::SmoothTransformation));
    coverLabel->setAlignment(Qt::AlignCenter);

    // TITLE
    titleLabel = new QLabel(title, this);
    titleLabel->setWordWrap(true);
    titleLabel->setAlignment(Qt::AlignCenter);

    // AUTHOR
    authorLabel = new QLabel(author, this);
    authorLabel->setAlignment(Qt::AlignCenter);

    topicsLabel = new QLabel(this);
    topicsLabel->setWordWrap(true);
    topicsLabel->setAlignment(Qt::AlignCenter);
    topicsLabel->setText(topics.join(" • "));

    layout->addWidget(coverLabel);
    layout->addWidget(titleLabel);
    layout->addWidget(authorLabel);
    layout->addWidget(topicsLabel);

    setLayout(layout);
}

void BookCard::mousePressEvent(QMouseEvent* event)
{
    emit clicked(titleLabel->text());
    QWidget::mousePressEvent(event);
}
