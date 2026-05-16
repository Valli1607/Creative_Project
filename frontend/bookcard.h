#pragma once

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QMouseEvent>

class BookCard : public QWidget
{
    Q_OBJECT

public:
    explicit BookCard(const QString& title,
                      const QString& author,
                      const QPixmap& cover,
                      const QStringList& topics,
                      QWidget* parent = nullptr);

signals:
    void clicked(QString title);

protected:
    void mousePressEvent(QMouseEvent* event) override;

private:
    QLabel* coverLabel;
    QLabel* titleLabel;
    QLabel* authorLabel;
    QLabel* topicsLabel;
};
