#ifndef GETCOVER_H
#define GETCOVER_H
#include <Lit.h>
#include <QPixmap>
#include <QMap>
#include <QGradient>
#include <QPainter>

static QMap<std::string, QColor> topicColors = {

// =========================
// ANTIQUITY / CLASSICAL WORLD
// =========================
{"Античность", QColor("#8B5E3C")},
    {"Древний Рим", QColor("#A0522D")},
    {"Древняя Греция", QColor("#6B4E71")},
    {"Древний Египет", QColor("#B8860B")},
    {"Древний Китай", QColor("#556B2F")},
    {"Древняя Индия", QColor("#4B3F72")},
    {"Древняя Япония", QColor("#2F4F4F")},
    {"Месопотамия", QColor("#7A4E2D")},
    {"Древний Ближний Восток", QColor("#8C6A4F")},
    {"Древний Восток", QColor("#6E5849")},
    {"Древние цивилизации", QColor("#6C5B4C")},

    // =========================
    // RELIGION / PHILOSOPHY
    // =========================
    {"Религия", QColor("#5E548E")},
    {"Религиоведение", QColor("#4A4E69")},
    {"Буддизм", QColor("#6D597A")},
    {"Тибетский буддизм", QColor("#7B2CBF")},
    {"Индуизм", QColor("#3A0CA3")},
    {"Исламская цивилизация", QColor("#2B2D42")},
    {"Христианство", QColor("#3D405B")},
    {"Философия", QColor("#264653")},
    {"Философия Востока", QColor("#1D3557")},
    {"Философия войны", QColor("#283618")},
    {"Психоанализ", QColor("#6D6875")},

    // =========================
    // EUROPE / REGIONS
    // =========================
    {"Европа", QColor("#355070")},
    {"История Европы", QColor("#3A506B")},
    {"Восточная Европа", QColor("#5C677D")},
    {"Северная Европа", QColor("#1C2541")},
    {"Балканский регион", QColor("#2A9D8F")},
    {"Средиземноморье", QColor("#E9C46A")},
    {"Французская революция", QColor("#E63946")},
    {"Итальянская история", QColor("#F4A261")},
    {"Итальянская культура", QColor("#E76F51")},
    {"Византийская империя", QColor("#3D348B")},
    {"Османская империя", QColor("#264653")},
    {"Российская империя", QColor("#1D3557")},
    {"Советский Союз", QColor("#8B0000")},
    {"Постсоветское пространство", QColor("#5F0F40")},

    // =========================
    // ASIA
    // =========================
    {"Азия", QColor("#2A9D8F")},
    {"Восточная Азия", QColor("#1B4332")},
    {"Центральная Азия", QColor("#2D6A4F")},
    {"Тибет", QColor("#6A040F")},
    {"Тибетский регион", QColor("#9D0208")},
    {"Древний Тибет", QColor("#370617")},
    {"Китайская политика", QColor("#283618")},
    {"Японская культура", QColor("#0B525B")},
    {"Эпоха Эдо", QColor("#1C1C1C")},
    {"Эпоха Мэйдзи", QColor("#3A5A40")},

    // =========================
    // AMERICAS
    // =========================
    {"Мезоамерика", QColor("#D62828")},
    {"Коренные народы Америки", QColor("#BC6C25")},
    {"Империя ацтеков", QColor("#9C6644")},
    {"История США", QColor("#1D2D44")},

    // =========================
    // WAR / POLITICS
    // =========================
    {"Военная история", QColor("#6A040F")},
    {"Военная стратегия", QColor("#9B2226")},
    {"Корейская война", QColor("#BB3E03")},
    {"Холодная война", QColor("#0A9396")},
    {"Революции", QColor("#AE2012")},
    {"Политические революции", QColor("#9B2226")},
    {"Империализм", QColor("#6F1D1B")},
    {"Колониализм", QColor("#540B0E")},

    // =========================
    // CULTURE / SOCIETY
    // =========================
    {"Культура", QColor("#577590")},
    {"Культурология", QColor("#4D908E")},
    {"Культурное наследие", QColor("#43AA8B")},
    {"Социальные науки", QColor("#277DA1")},
    {"Антропология", QColor("#90BE6D")},
    {"Культурная антропология", QColor("#43AA8B")},
    {"Этнография", QColor("#4E8098")},
    {"История человечества", QColor("#6D6875")},

    // =========================
    // ECONOMY / MODERNITY
    // =========================
    {"Капитализм", QColor("#2B2D42")},
    {"Социализм", QColor("#8B0000")},
    {"Глобализация", QColor("#264653")},
    {"Индустриализация", QColor("#1D3557")},
    {"Индустриальная революция", QColor("#457B9D")},
    {"Технологический прогресс", QColor("#219EBC")},


    // =========================
    // REVOLUTION / POLITICS
    // =========================
    {"Русская революция", QColor("#8B0000")},
    {"Социализм", QColor("#B22222")},
    // =========================
    // EUROPE / HISTORY
    // =========================
    {"Европейская история", QColor("#355070")},
    {"Итальянская история", QColor("#F4A261")},
    {"Славянские народы", QColor("#4A5568")},

    // =========================
    // MODERNITY / SYSTEMS
    // =========================
    {"Глобализация", QColor("#2A9D8F")},
    {"Индустриальная революция", QColor("#457B9D")},

    // =========================
    // PHILOSOPHY
    // =========================
    {"Политическая философия", QColor("#3A0CA3")},

    // =========================
    // CULTURAL / CLASSICAL ERA
    // =========================
    {"Ренессанс", QColor("#E76F51")},

    // =========================
    // MYTH / SYMBOLIC SYSTEMS
    // =========================
    {"Мифология", QColor("#B08968")}
};

static QPixmap getCover(const Literature& book) {
    QColor bg = topicColors.value(book.getTopics()[0], QColor("#444444"));
    if (bg == QColor("#444444")) QColor bg = topicColors.value(book.getTopics()[1], QColor("#444444"));
    if (bg == QColor("#444444")) QColor bg = topicColors.value(book.getTopics()[2], QColor("#444444"));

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
    QFont titleFont("Times New Roman", 20);
    titleFont.setBold(true);
    painter.setFont(titleFont);

    QRect titleRect(20, 40, 200, 200);

    painter.drawText(titleRect,Qt::AlignCenter | Qt::TextWordWrap, QString::fromStdString(book.getTitle()));

    QFont authorFont("Times New Roman", 14);
    painter.setFont(authorFont);

    painter.drawText(QRect(20, 300, 200, 40), Qt::AlignCenter, QString::fromStdString(book.getAuthor()));

    return pixmap;
}

#endif // GETCOVER_H
