#pragma once

#include <QWidget>
#include <QGridLayout>
#include <QScrollArea>
#include <QVector>

#include "bookcard.h"
#include "Literature.h"
#include "flowlayout.h"

class BookArea : public QScrollArea
{
    Q_OBJECT

public:
    explicit BookArea(QWidget* parent = nullptr);

    void setBooks(const std::vector<Literature>& books);

signals:
    void bookSelected(QString title);

private:
    QWidget* container;
    FlowLayout* layout;

    int columns = width() / 60; // adjust later for resize responsiveness
};
