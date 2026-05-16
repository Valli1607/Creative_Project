#ifndef BOOKPAGE_H
#define BOOKPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "Lit.h"

class BookPage : public QWidget
{
    Q_OBJECT

public:
    explicit BookPage(QWidget* parent = nullptr);

    void setBook(const Literature& book);

    std::function<bool(const Literature&)> isLikedFn;

signals:
    void backRequested();
    void like(QString title);

private:
    Literature curBook;
    QLabel* coverLabel;
    QLabel* titleLabel;
    QLabel* authorLabel;
    QLabel* dateLabel;
    QLabel* descriptionLabel;
    QWidget* topicsContainer;
    QWidget* tagsContainer;

    QPushButton* likeButton;
    QPushButton* backBtn;

    QLabel * topicsLabel;
    QLabel * tagsLabel;
};

#endif // BOOKPAGE_H
