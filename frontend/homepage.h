#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>

#include "bookarea.h"
#include "User.h"
class Recommender{};
class HomePage : public QWidget
{
    Q_OBJECT

public:
    explicit HomePage(QWidget* parent = nullptr, Recommender * recommender = nullptr);

signals:
    void searchRequested(QString query);
    void bookSelected(QString title);

private:
    Recommender* backend;

    QLabel* greetingLabel;
    QLineEdit* searchBar;

    BookArea* recommendationsArea;

    QVBoxLayout* layout;
};

#endif // HOMEPAGE_H
