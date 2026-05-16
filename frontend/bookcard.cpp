#include "bookcard.h"

BookCard::BookCard(const QString& title,
                   const QString& author,
                   const QPixmap& cover,
                   const QStringList& topics,
                   QWidget* parent)
    : QWidget(parent)
{
    setMinimumHeight(370);
    setMaximumWidth(180);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::MinimumExpanding);
    setCursor(Qt::PointingHandCursor);
    setObjectName("BookCard");

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(6);
    layout->setContentsMargins(8, 8, 8, 8);

    // COVER
    coverLabel = new QLabel(this);
    coverLabel->setFixedSize(110, 160);

    coverLabel->setPixmap(
        cover.scaled(
            coverLabel->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );

    coverLabel->setAlignment(Qt::AlignCenter);

    // TITLE
    titleLabel = new QLabel(title, this);
    titleLabel->setWordWrap(true);
    titleLabel->setAlignment(Qt::AlignCenter);

    // AUTHOR
    authorLabel = new QLabel(author, this);
    authorLabel->setAlignment(Qt::AlignCenter);
    authorLabel->setWordWrap(true);

    topicsLabel = new QLabel(this);

    topicsLabel->setWordWrap(true);
    topicsLabel->setAlignment(Qt::AlignCenter);
    topicsLabel->setText(topics.join(" • "));

    int baseSize = qApp->font().pointSize();

    topicsLabel->setStyleSheet(
        QString(
            "font-size: %1pt;"
            "color: gray;"
            ).arg(baseSize - 2)
        );

    layout->addWidget(
        coverLabel,
        0,
        Qt::AlignHCenter
        );
    layout->addWidget(titleLabel);
    layout->addWidget(authorLabel);
    layout->addWidget(topicsLabel);

    setLayout(layout);
    layout->addStretch();
}

void BookCard::mousePressEvent(QMouseEvent* event)
{
    emit clicked(titleLabel->text());
    QWidget::mousePressEvent(event);
}
