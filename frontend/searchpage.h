#ifndef SEARCHPAGE_H
#define SEARCHPAGE_H

#include <QWidget>

#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>

#include "bookarea.h"
#include "Lit.h"

class SearchPage : public QWidget
{
    Q_OBJECT

public:
    explicit SearchPage(QWidget* parent = nullptr, Recommender * backend = nullptr);

    //void setUser(const User& user);
    void performSearch(const QString& query);

signals:
    void bookSelected(QString title);
    void searchRequested(QString query);

private:
    //User currentUser;

    QLineEdit* searchBar;
    QLabel* titleLabel;
    BookArea* resultsArea;

    QVBoxLayout* layout;

    Recommender* backend;
};
#endif // SEARCHPAGE_H
