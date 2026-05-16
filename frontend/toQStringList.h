#pragma once
#ifndef TOQSTRINGLIST_H
#define TOQSTRINGLIST_H

#include <QString>
#include <vector>
#include <QList>

static QStringList intoQStringList(const std::vector<std::string>& vec) {
    QStringList list;

    for (const auto& s : vec)
    {
        list << QString::fromStdString(s);
    }

    return list;
}

#endif // TOQSTRINGLIST_H
