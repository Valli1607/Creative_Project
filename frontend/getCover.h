#ifndef GETCOVER_H
#define GETCOVER_H
#include <Lit.h>
#include <QPixmap>
#include <QMap>
#include <QGradient>
#include <QPainter>

QMap<std::string, QColor> topicColors = {
    {},
    };

QPixmap getCover(const Literature& book) {
    QColor bg = topicColors.value(book.getTopics()[0], QColor("#444444"));

    int brightness = bg.red() * 0.299 + bg.green() * 0.587 + bg.blue() * 0.114;
    QColor txt = brightness > 186 ? Qt::black : Qt::white;

    uint hash = qHash(QString::fromStdString(book.getTitle()));
    int direction = hash % 4;
    QLinearGradient gradient;

    switch(direction) {
    case 0 : gradient = QLinearGradient(0, 0, 240, 360);
    case 1 : gradient = QLinearGradient(240, 0, 0, 360);
    case 2 : gradient = QLinearGradient(0, 0, 0, 360);
    case 3 : gradient = QLinearGradient(0, 0, 240, 0);
    }

    QColor bg2 = (hash % 2) ? bg.lighter(140) : bg.darker(140);

    gradient.setColorAt(0, bg);
    gradient.setColorAt(1, bg2);

    QPixmap pixmap(240, 360);
    QPainter painter(&pixmap);

    painter.fillRect(pixmap.rect(), gradient);

    painter.setPen(txt);
    QFont titleFont("Times New Roman", 18);
    titleFont.setBold(true);
    painter.setFont(titleFont);

    QRect titleRect(20, 40, 200, 200);

    painter.drawText(titleRect,Qt::AlignCenter | Qt::TextWordWrap, QString::fromStdString(book.getTitle()));

    QFont authorFont("Times New Roman", 12);
    painter.setFont(authorFont);

    painter.drawText(QRect(20, 300, 200, 40), Qt::AlignCenter, QString::fromStdString(book.getAuthor()));

    return pixmap;
}

#endif // GETCOVER_H
