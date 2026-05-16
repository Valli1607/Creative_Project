#pragma once

#include <QWidget>
#include <QGridLayout>
#include <QScrollArea>
#include <QVector>

#include "bookcard.h"
#include "Literature.h"

class BookArea : public QScrollArea
{
    Q_OBJECT

public:
    explicit BookArea(QWidget* parent = nullptr);

    void setBooks(const QVector<Literature>& books);

signals:
    void bookSelected(QString title);

private:
    QWidget* container;
    QGridLayout* layout;

    int columns = width() / 120; // adjust later for resize responsiveness
};
